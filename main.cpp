#include "collision_avoidance.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <fstream>

using namespace std;

// ==================== SIMULATION SCENARIOS ====================

void printHeader(const string& title) {
    cout << "\n" << string(60, '=') << endl;
    cout << "  " << title << endl;
    cout << string(60, '=') << endl;
}

void printCollisionWarnings(const vector<CollisionWarning>& warnings) {
    if (warnings.empty()) {
        cout << "[OK] No collision threats detected. Safe to proceed.\n";
        return;
    }
    
    cout << "\n[WARNING] COLLISION WARNINGS DETECTED:\n";
    cout << string(60, '-') << endl;
    
    for (const auto& w : warnings) {
        cout << "Vehicle #" << w.vehicle2->id 
             << " (" << w.vehicle2->type << ")\n";
        cout << "  Position: (" << fixed << setprecision(1) 
             << w.vehicle2->position.x << ", " << w.vehicle2->position.y << ")\n";
        cout << "  Time to Collision: " << w.timeToCollision << " seconds\n";
        cout << "  Severity: ";
        
        if (w.severity == "CRITICAL") cout << "[!!!] CRITICAL - EMERGENCY BRAKE!";
        else if (w.severity == "DANGER") cout << "[!!] DANGER - BRAKE NOW!";
        else if (w.severity == "WARNING") cout << "[!] WARNING - Slow down";
        else cout << "[OK] SAFE";
        
        cout << "\n" << string(60, '-') << endl;
    }
}

// Scenario 1: Highway Lane Change
void scenario1_HighwayLaneChange() {
    printHeader("SCENARIO 1: Highway Lane Change");
    
    Rectangle world(250, 250, 500, 500); //Center point (x,y)=(250,250) & width height =(500,500)
    
    // Tesla in middle lane, moving at 70 mph (31.3 m/s)
    Vehicle tesla(1, Point(250, 250), Vector2D(0, -31.3), 5, 4, "Tesla Model 3");  //starting position (250,250): Vector2D(0= Not moving, -31.3= 31.3m/s=70mph in Y direction)
    
    // Car in left lane (blind spot)
    Vehicle car1(2, Point(240, 260), Vector2D(0, -30), 5, 4, "sedan"); // Bounding Box 5m wide and 4m long
    
    // Slow car ahead
    Vehicle car2(3, Point(250, 200), Vector2D(0, -20), 5, 4, "sedan");
    
    TeslaAutopilot autopilot(&tesla, world);
    autopilot.addVehicle(&car1);
    autopilot.addVehicle(&car2);
    autopilot.rebuildQuadtree();
    
    cout << "\nTesla attempting lane change to left...\n";
    cout << "Tesla: Position (" << tesla.position.x << ", " << tesla.position.y 
         << "), Speed: 70 mph\n";
    
    auto warnings = autopilot.detectCollisions(60.0);
    printCollisionWarnings(warnings);
    
    if (!warnings.empty()) {
        cout << "\n[BLOCKED] DECISION: Lane change BLOCKED - vehicle in blind spot!\n";
        cout << "   Action: Maintain lane and reduce speed.\n";
    }
}

// Scenario 2: Sudden Braking Ahead
void scenario2_SuddenBraking() {
    printHeader("SCENARIO 2: Sudden Braking Ahead");
    
    Rectangle world(250, 250, 500, 500);
    
    // Tesla moving at 60 mph (26.8 m/s)
    Vehicle tesla(1, Point(250, 300), Vector2D(0, -26.8), 5, 4, "Tesla Model 3");
    
    // Car ahead suddenly brakes (slowing down)
    Vehicle car1(2, Point(250, 250), Vector2D(0, -10), 5, 4, "sedan");
    
    TeslaAutopilot autopilot(&tesla, world);
    autopilot.addVehicle(&car1);
    autopilot.rebuildQuadtree();
    
    cout << "\nCar ahead braking suddenly!\n";
    cout << "Tesla: Speed 60 mph | Car ahead: Speed 22 mph (braking)\n";
    
    auto warnings = autopilot.detectCollisions(80.0);
    printCollisionWarnings(warnings);
    
    if (!warnings.empty()) {
        for (const auto& w : warnings) {
            if (w.timeToCollision < 2.0) {
                cout << "\n[CRITICAL] DECISION: EMERGENCY BRAKE + check adjacent lanes\n";
            } else {
                cout << "\n[WARNING] DECISION: MODERATE BRAKE to match speed\n";
            }
        }
    }
}

// Scenario 3: Pedestrian Crossing
void scenario3_PedestrianCrossing() {
    printHeader("SCENARIO 3: Pedestrian Crossing");
    
    Rectangle world(250, 250, 500, 500);
    
    // Tesla approaching intersection at 30 mph (13.4 m/s)
    Vehicle tesla(1, Point(250, 280), Vector2D(0, -13.4), 5, 4, "Tesla Model 3");
    
    // Pedestrian stepping into crosswalk
    Vehicle pedestrian(2, Point(255, 250), Vector2D(-1.5, 0), 1, 1, "pedestrian");
    
    TeslaAutopilot autopilot(&tesla, world);
    autopilot.addVehicle(&pedestrian);
    autopilot.rebuildQuadtree();
    
    cout << "\nPedestrian detected entering crosswalk!\n";
    cout << "Tesla: Speed 30 mph approaching intersection\n";
    
    auto warnings = autopilot.detectCollisions(50.0);
    printCollisionWarnings(warnings);
    
    if (!warnings.empty()) {
        cout << "\n[CRITICAL] DECISION: EMERGENCY BRAKE!\n";
        cout << "   Pedestrian has right of way. Full stop required.\n";
    }
}

// Scenario 4: Multi-vehicle highway
void scenario4_MultiVehicleHighway() {
    printHeader("SCENARIO 4: Busy Highway - Multiple Vehicles");
    
    Rectangle world(500, 500, 1000, 1000);
    
    // Tesla in middle lane
    Vehicle tesla(1, Point(500, 500), Vector2D(0, -30), 5, 4, "Tesla Model 3");
    
    // Create 20 random vehicles
    vector<Vehicle*> vehicles;
    vehicles.push_back(&tesla);
    
    srand(42);  // Fixed seed for reproducibility
    for (int i = 2; i <= 20; i++) {
        double x = 450 + (rand() % 100);  // X: 450-550 (3 lanes)
        double y = 300 + (rand() % 400);  // Y: 300-700
        double vx = 0;
        double vy = -20 - (rand() % 20);  // Speed: -20 to -40 m/s
        
        vehicles.push_back(new Vehicle(i, Point(x, y), Vector2D(vx, vy), 5, 4, "car"));
    }
    
    TeslaAutopilot autopilot(&tesla, world);
    for (int i = 1; i < vehicles.size(); i++) {
        autopilot.addVehicle(vehicles[i]);
    }
    autopilot.rebuildQuadtree();
    
    cout << "\nBusy highway with 20 vehicles...\n";
    cout << "Tesla position: (" << tesla.position.x << ", " << tesla.position.y << ")\n";
    
    // Performance comparison
    int bruteForceChecks = autopilot.bruteForceCollisionChecks();
    int quadtreeChecks = autopilot.quadtreeCollisionChecks(60.0);
    
    cout << "\n[STATS] PERFORMANCE COMPARISON:\n";
    cout << "  Brute Force: " << bruteForceChecks << " collision checks needed\n";
    cout << "  Quadtree:    " << quadtreeChecks << " vehicles checked\n";
    cout << "  Speedup:     " << (double)bruteForceChecks / quadtreeChecks << "x faster\n";
    
    auto warnings = autopilot.detectCollisions(60.0);
    cout << "\nTotal collision warnings: " << warnings.size() << endl;
    
    // Cleanup
    for (int i = 1; i < vehicles.size(); i++) {
        delete vehicles[i];
    }
}

// ==================== PERFORMANCE BENCHMARKS ====================

void performanceBenchmark() {
    printHeader("PERFORMANCE BENCHMARK");
    
    ofstream csvFile("performance_data.csv");
    csvFile << "NumVehicles,BruteForceChecks,QuadtreeChecks,BruteForceTime_us,QuadtreeTime_us\n";
    
    vector<int> vehicleCounts = {10, 20, 50, 100, 200, 500};
    
    cout << "\nRunning benchmarks for different vehicle counts...\n\n";
    cout << setw(12) << "Vehicles" 
         << setw(15) << "Brute Force" 
         << setw(15) << "Quadtree"
         << setw(15) << "Speedup" << endl;
    cout << string(60, '-') << endl;
    
    for (int numVehicles : vehicleCounts) {
        Rectangle world(500, 500, 1000, 1000);
        Vehicle tesla(1, Point(500, 500), Vector2D(0, -30), 5, 4, "Tesla");
        
        vector<Vehicle*> vehicles;
        vehicles.push_back(&tesla);
        
        // Create random vehicles
        srand(42);
        for (int i = 2; i <= numVehicles; i++) {
            double x = 300 + (rand() % 400);
            double y = 300 + (rand() % 400);
            double vx = -5 + (rand() % 10);
            double vy = -30 - (rand() % 20);
            vehicles.push_back(new Vehicle(i, Point(x, y), Vector2D(vx, vy), 5, 4, "car"));
        }
        
        TeslaAutopilot autopilot(&tesla, world);
        for (int i = 1; i < vehicles.size(); i++) {
            autopilot.addVehicle(vehicles[i]);
        }
        autopilot.rebuildQuadtree();
        
        // Brute force count
        int bruteForceChecks = autopilot.bruteForceCollisionChecks();
        
        // Quadtree count
        int quadtreeChecks = autopilot.quadtreeCollisionChecks(60.0);
        
        // Timing (microseconds)
        auto start = chrono::high_resolution_clock::now();
        for (int i = 0; i < 1000; i++) {
            autopilot.bruteForceCollisionChecks();
        }
        auto end = chrono::high_resolution_clock::now();
        long long bruteForceTime = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000;
        
        start = chrono::high_resolution_clock::now();
        for (int i = 0; i < 1000; i++) {
            autopilot.quadtreeCollisionChecks(60.0);
        }
        end = chrono::high_resolution_clock::now();
        long long quadtreeTime = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000;
        
        double speedup = (double)bruteForceChecks / quadtreeChecks;
        
        cout << setw(12) << numVehicles
             << setw(15) << bruteForceChecks
             << setw(15) << quadtreeChecks
             << setw(14) << fixed << setprecision(1) << speedup << "x" << endl;
        
        csvFile << numVehicles << "," << bruteForceChecks << "," << quadtreeChecks 
                << "," << bruteForceTime << "," << quadtreeTime << "\n";
        
        // Cleanup
        for (int i = 1; i < vehicles.size(); i++) {
            delete vehicles[i];
        }
    }
    
    csvFile.close();
    cout << "\n[OK] Performance data saved to performance_data.csv\n";
}

// ==================== MAIN ====================

int main() {
    cout << "\n";
    cout << "============================================================\n";
    cout << "                                                            \n";
    cout << "        REAL-TIME COLLISION DETECTION SYSTEM                \n";
    cout << "        For Autonomous Vehicles                             \n";
    cout << "        Using Quadtree Spatial Partitioning                 \n";
    cout << "                                                            \n";
    cout << "============================================================\n";
    
    // Run all scenarios
    scenario1_HighwayLaneChange();
    cout << "\nPress Enter to continue...";
    cin.get();
    
    scenario2_SuddenBraking();
    cout << "\nPress Enter to continue...";
    cin.get();
    
    scenario3_PedestrianCrossing();
    cout << "\nPress Enter to continue...";
    cin.get();
    
    scenario4_MultiVehicleHighway();
    cout << "\nPress Enter to continue...";
    cin.get();
    
    performanceBenchmark();
    
    printHeader("SIMULATION COMPLETE");
    cout << "\n[OK] All scenarios completed successfully!\n";
    cout << "[OK] Performance data generated for analysis.\n\n";
    
    return 0;
}