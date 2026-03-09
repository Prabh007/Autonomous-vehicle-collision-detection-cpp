#ifndef COLLISION_AVOIDANCE_H
#define COLLISION_AVOIDANCE_H

#include <vector>
#include <memory>
#include <cmath>
#include <string>
#include <iostream>

// ==================== BASIC STRUCTURES ====================

struct Point {
    double x, y;
    
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    
    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

struct Vector2D {
    double x, y;
    
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}
    
    double magnitude() const {
        return std::sqrt(x * x + y * y);
    }
};

struct Rectangle {
    Point center;
    double width, height;
    
    Rectangle(Point center, double width, double height)
        : center(center), width(width), height(height) {}
    
    Rectangle(double x, double y, double w, double h)
        : center(x, y), width(w), height(h) {}
    
    bool contains(const Point& p) const {
        double halfW = width / 2.0;
        double halfH = height / 2.0;
        return (p.x >= center.x - halfW && p.x <= center.x + halfW &&
                p.y >= center.y - halfH && p.y <= center.y + halfH);
    }
    
    bool intersects(const Rectangle& other) const {
        double halfW1 = width / 2.0;
        double halfH1 = height / 2.0;
        double halfW2 = other.width / 2.0;
        double halfH2 = other.height / 2.0;
        
        return !(center.x + halfW1 < other.center.x - halfW2 ||
                 center.x - halfW1 > other.center.x + halfW2 ||
                 center.y + halfH1 < other.center.y - halfH2 ||
                 center.y - halfH1 > other.center.y + halfH2);
    }
};

// ==================== VEHICLE CLASS ====================

class Vehicle {
public:
    int id;
    Point position;
    Vector2D velocity;
    Rectangle boundingBox;
    std::string type;  // "car", "truck", "pedestrian", etc.
    
    Vehicle(int id, Point pos, Vector2D vel, double width, double height, std::string type = "car")
        : id(id), position(pos), velocity(vel), 
          boundingBox(pos, width, height), type(type) {}
    
    // Predict future position after 'time' seconds
    Point predictPosition(double time) const {
        return Point(position.x + velocity.x * time,
                    position.y + velocity.y * time);
    }
    
    // Update bounding box based on current position
    void updateBoundingBox() {
        boundingBox.center = position;
    }
    
    // Move vehicle forward by deltaTime
    void move(double deltaTime) {
        position.x += velocity.x * deltaTime;
        position.y += velocity.y * deltaTime;
        updateBoundingBox();
    }
};

// ==================== QUADTREE NODE ====================

class QuadNode {
public:
    Rectangle boundary;
    std::vector<Vehicle*> vehicles;
    int capacity;  // Max vehicles before subdivision
    bool divided;
    
    // Four children (quadrants)
    std::unique_ptr<QuadNode> northwest;
    std::unique_ptr<QuadNode> northeast;
    std::unique_ptr<QuadNode> southwest;
    std::unique_ptr<QuadNode> southeast;
    
    QuadNode(Rectangle boundary, int capacity = 4)
        : boundary(boundary), capacity(capacity), divided(false) {}
    
    // Insert a vehicle into the quadtree
    bool insert(Vehicle* vehicle) {
        // If vehicle is not in this boundary, return false
        if (!boundary.contains(vehicle->position)) {
            return false;
        }
        
        // If there's space and not divided, add it here
        if (vehicles.size() < capacity && !divided) {
            vehicles.push_back(vehicle);
            return true;
        }
        
        // Otherwise, subdivide if needed and insert into children
        if (!divided) {
            subdivide();
        }
        
        // Try to insert into one of the children
        if (northwest->insert(vehicle)) return true;
        if (northeast->insert(vehicle)) return true;
        if (southwest->insert(vehicle)) return true;
        if (southeast->insert(vehicle)) return true;
        
        return false;  // Shouldn't reach here
    }
    
    // Subdivide this node into 4 children
    void subdivide() {
        double x = boundary.center.x;
        double y = boundary.center.y;
        double w = boundary.width / 2.0;
        double h = boundary.height / 2.0;
        
        northwest = std::make_unique<QuadNode>(
            Rectangle(x - w/2, y - h/2, w, h), capacity);
        northeast = std::make_unique<QuadNode>(
            Rectangle(x + w/2, y - h/2, w, h), capacity);
        southwest = std::make_unique<QuadNode>(
            Rectangle(x - w/2, y + h/2, w, h), capacity);
        southeast = std::make_unique<QuadNode>(
            Rectangle(x + w/2, y + h/2, w, h), capacity);
        
        divided = true;
        
        // Redistribute existing vehicles to children
        for (Vehicle* v : vehicles) {
            northwest->insert(v) || northeast->insert(v) ||
            southwest->insert(v) || southeast->insert(v);
        }
        vehicles.clear();  // Clear this node's list
    }
    
    // Query for vehicles within a range
    void query(const Rectangle& range, std::vector<Vehicle*>& found) {
        // If range doesn't intersect this boundary, return
        if (!boundary.intersects(range)) {
            return;
        }
        
        // Check vehicles in this node
        for (Vehicle* v : vehicles) {
            if (range.contains(v->position)) {
                found.push_back(v);
            }
        }
        
        // Recursively check children if divided
        if (divided) {
            northwest->query(range, found);
            northeast->query(range, found);
            southwest->query(range, found);
            southeast->query(range, found);
        }
    }
};

// ==================== COLLISION DETECTION ====================

struct CollisionWarning {
    Vehicle* vehicle1;
    Vehicle* vehicle2;
    double timeToCollision;
    std::string severity;  // "SAFE", "WARNING", "DANGER", "CRITICAL"
    
    CollisionWarning(Vehicle* v1, Vehicle* v2, double ttc, std::string sev)
        : vehicle1(v1), vehicle2(v2), timeToCollision(ttc), severity(sev) {}
};

class CollisionDetector {
public:
    // Calculate time to collision between two vehicles
    static double calculateTimeToCollision(const Vehicle& v1, const Vehicle& v2) {
        // Current distance
        double currentDist = v1.position.distanceTo(v2.position);
        
        // Relative velocity (closing speed)
        double relVelX = v2.velocity.x - v1.velocity.x;
        double relVelY = v2.velocity.y - v1.velocity.y;
        double closingSpeed = std::sqrt(relVelX * relVelX + relVelY * relVelY);
        
        if (closingSpeed < 0.1) {  // Vehicles not approaching
            return 999.0;  // Return large number (effectively infinite)
        }
        
        // Estimate time to collision
        // This is simplified - assumes straight-line movement
        double minSafeDistance = (v1.boundingBox.width + v2.boundingBox.width) / 2.0;
        double distanceToCollision = currentDist - minSafeDistance;
        
        if (distanceToCollision <= 0) {
            return 0.0;  // Already colliding!
        }
        
        return distanceToCollision / closingSpeed;
    }
    
    // Check if two bounding boxes will collide
    static bool willCollide(const Vehicle& v1, const Vehicle& v2, double lookaheadTime) {
        // Predict future positions
        Point futurePos1 = v1.predictPosition(lookaheadTime);
        Point futurePos2 = v2.predictPosition(lookaheadTime);
        
        // Create future bounding boxes
        Rectangle futureBbox1(futurePos1, v1.boundingBox.width, v1.boundingBox.height);
        Rectangle futureBbox2(futurePos2, v2.boundingBox.width, v2.boundingBox.height);
        
        return futureBbox1.intersects(futureBbox2);
    }
    
    // Assess collision severity based on time to collision
    static std::string assessSeverity(double ttc) {
        if (ttc > 3.0) return "SAFE";
        if (ttc > 2.0) return "WARNING";
        if (ttc > 1.0) return "DANGER";
        return "CRITICAL";
    }
};

// ==================== TESLA AUTOPILOT SYSTEM ====================

class TeslaAutopilot {
private:
    Vehicle* tesla;
    std::vector<Vehicle*> allVehicles;
    std::unique_ptr<QuadNode> quadtree;
    Rectangle worldBounds;
    
public:
    TeslaAutopilot(Vehicle* tesla, Rectangle worldBounds)
        : tesla(tesla), worldBounds(worldBounds) {
        quadtree = std::make_unique<QuadNode>(worldBounds, 4);
    }
    
    void addVehicle(Vehicle* vehicle) {
        allVehicles.push_back(vehicle);
    }
    
    // Rebuild quadtree each frame (objects are moving)
    void rebuildQuadtree() {
        quadtree = std::make_unique<QuadNode>(worldBounds, 4);
        for (Vehicle* v : allVehicles) {
            quadtree->insert(v);
        }
    }
    
    // Find nearby vehicles using quadtree
    std::vector<Vehicle*> findNearbyVehicles(double searchRadius) {
        Rectangle searchArea(
            tesla->position,
            searchRadius * 2,
            searchRadius * 2
        );
        
        std::vector<Vehicle*> nearby;
        quadtree->query(searchArea, nearby);
        return nearby;
    }
    
    // Detect potential collisions
    std::vector<CollisionWarning> detectCollisions(double searchRadius = 50.0) {
        std::vector<CollisionWarning> warnings;
        
        // Find nearby vehicles using quadtree
        std::vector<Vehicle*> nearby = findNearbyVehicles(searchRadius);
        
        // Check each nearby vehicle for collision
        for (Vehicle* other : nearby) {
            if (other->id == tesla->id) continue;  // Skip self
            
            double ttc = CollisionDetector::calculateTimeToCollision(*tesla, *other);
            
            if (ttc < 5.0) {  // Only report if collision within 5 seconds
                std::string severity = CollisionDetector::assessSeverity(ttc);
                warnings.push_back(CollisionWarning(tesla, other, ttc, severity));
            }
        }
        
        return warnings;
    }
    
    // Compare: brute force vs quadtree performance
    int bruteForceCollisionChecks() {
        int checks = 0;
        for (size_t i = 0; i < allVehicles.size(); i++) {
            for (size_t j = i + 1; j < allVehicles.size(); j++) {
                checks++;
            }
        }
        return checks;
    }
    
    int quadtreeCollisionChecks(double searchRadius = 50.0) {
        std::vector<Vehicle*> nearby = findNearbyVehicles(searchRadius);
        return nearby.size();  // Only check against nearby vehicles
    }
};

#endif // COLLISION_AVOIDANCE_H
