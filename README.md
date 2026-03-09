# Autonomous Vehicle Collision Detection using Quadtree Spatial Partitioning

A C++ project that simulates real-time collision detection for autonomous vehicles using quadtree-based spatial partitioning, bounding-box overlap checks, and time-to-collision (TTC) analysis.

## Why this project matters
Naive collision detection compares every vehicle against every other vehicle, which quickly becomes expensive as traffic density increases. This project organizes vehicles in a quadtree so the simulation only evaluates nearby objects, making collision checks more scalable for real-time systems.

## Key features
- Quadtree spatial partitioning for efficient 2D search
- Bounding-box collision detection with moving vehicles
- Time-to-collision estimation for early warning decisions
- Four realistic traffic scenarios:
  - highway lane change
  - sudden braking ahead
  - pedestrian crossing
  - multi-vehicle highway traffic
- Benchmark mode comparing quadtree queries against brute-force checks
- Optional Python visualization script for diagrams and performance charts

## Tech stack
- C++14
- Standard Template Library (STL)
- Python 3 for visualization output
- PowerPoint presentation included in `docs/`

## Repository structure
```text
.
├── collision_avoidance.h
├── main.cpp
├── visualize.py
├── docs/
│   └── project_presentation.pptx
└── outputs/
```

## How it works
1. Vehicles are inserted into a quadtree based on position.
2. The ego vehicle queries a search region instead of scanning the full world.
3. Nearby objects are checked for overlap risk and time-to-collision.
4. The system assigns severity labels such as warning, danger, or critical.

## Complexity
- Quadtree insertion: approximately `O(log n)` on average
- Nearby-object query: approximately `O(log n + k)` where `k` is the number of returned objects
- Brute-force comparison baseline: `O(n^2)`

## Included scenarios
### 1) Highway lane change
Evaluates whether a lane change should be blocked due to a vehicle in the blind spot.

### 2) Sudden braking ahead
Estimates TTC when the lead vehicle slows down abruptly and recommends braking behavior.

### 3) Pedestrian crossing
Detects a pedestrian entering the path of travel and triggers an emergency stop decision.

### 4) Busy highway traffic
Generates multiple vehicles and compares quadtree checks with brute-force checks.

## Example benchmark result
The benchmark logic compares the number of comparisons required by each approach. In the class presentation, the quadtree implementation achieved strong efficiency gains as the number of vehicles increased, including a reported 2,436x speedup at 500 vehicles.

## Build and run
### Compile
```bash
g++ -std=c++14 -O2 main.cpp -o collision_demo
```

### Run
```bash
./collision_demo
```

The executable prints scenario results and writes benchmark output to `performance_data.csv` in the repository root.

## Generate visualizations
```bash
python3 visualize.py
```
Generated images are saved to `outputs/`.

## Interview talking points
- Implemented a quadtree from scratch to reduce unnecessary collision comparisons in 2D space.
- Applied TTC logic to move from reactive collision checks to predictive warning generation.
- Benchmarked the solution against a brute-force baseline to show scalability.
- Modeled realistic scenarios instead of a single toy example.

## Resume-ready summary
Built a C++ collision detection system for autonomous vehicle simulation using quadtree spatial partitioning, bounding-box checks, and time-to-collision analysis. Benchmarked the approach against brute-force search and demonstrated significant speedups in dense traffic scenarios.
