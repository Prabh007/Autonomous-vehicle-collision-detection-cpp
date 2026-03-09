"""
Tesla Collision Avoidance - Visual Simulation
Demonstrates quadtree spatial partitioning for collision detection
"""

import matplotlib.pyplot as plt
import matplotlib.patches as patches
from matplotlib.animation import FuncAnimation
import numpy as np
import pandas as pd
import os

# ==================== SAVE PATH SETUP ====================

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
OUTPUT_DIR = os.path.join(BASE_DIR, 'outputs')
os.makedirs(OUTPUT_DIR, exist_ok=True)

def save_path(filename):
    return os.path.join(OUTPUT_DIR, filename)

# ==================== VISUALIZATION FUNCTIONS ====================

def plot_quadtree_demo():
    """Create a visual representation of quadtree spatial partitioning"""
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 7))
    
    # Left plot: Brute Force (all connections)
    ax1.set_title('Brute Force: Check ALL pairs\n190 collision checks', 
                  fontsize=14, fontweight='bold')
    ax1.set_xlim(0, 100)
    ax1.set_ylim(0, 100)
    ax1.set_aspect('equal')
    ax1.grid(True, alpha=0.3)
    ax1.set_xlabel('X Position (meters)', fontsize=11)
    ax1.set_ylabel('Y Position (meters)', fontsize=11)
    
    # Generate random vehicle positions
    np.random.seed(42)
    n_vehicles = 20
    positions = np.random.rand(n_vehicles, 2) * 100
    
    # Tesla at center
    tesla_pos = np.array([50, 50])
    
    # Draw all vehicles
    for pos in positions:
        circle = plt.Circle(pos, 2, color='blue', alpha=0.6)
        ax1.add_patch(circle)
    
    # Draw Tesla
    tesla_circle = plt.Circle(tesla_pos, 2.5, color='red', alpha=0.8)
    ax1.add_patch(tesla_circle)
    ax1.text(tesla_pos[0], tesla_pos[1]-6, 'TESLA', ha='center', 
             fontweight='bold', fontsize=10)
    
    # Draw lines from Tesla to ALL vehicles (brute force)
    for pos in positions:
        ax1.plot([tesla_pos[0], pos[0]], [tesla_pos[1], pos[1]], 
                'gray', alpha=0.2, linewidth=0.5)
    
    # Right plot: Quadtree (only nearby)
    ax2.set_title('Quadtree: Check only NEARBY vehicles\n4 collision checks (47x faster!)', 
                  fontsize=14, fontweight='bold')
    ax2.set_xlim(0, 100)
    ax2.set_ylim(0, 100)
    ax2.set_aspect('equal')
    ax2.grid(True, alpha=0.3)
    ax2.set_xlabel('X Position (meters)', fontsize=11)
    ax2.set_ylabel('Y Position (meters)', fontsize=11)
    
    # Draw quadtree boundaries
    ax2.plot([50, 50], [0, 100], 'green', linewidth=2, alpha=0.5)
    ax2.plot([0, 100], [50, 50], 'green', linewidth=2, alpha=0.5)
    ax2.plot([75, 75], [50, 100], 'green', linewidth=1.5, alpha=0.4)
    ax2.plot([50, 100], [75, 75], 'green', linewidth=1.5, alpha=0.4)
    
    # Search radius around Tesla
    search_circle = plt.Circle(tesla_pos, 25, color='yellow', alpha=0.15, 
                               linewidth=2, edgecolor='orange', linestyle='--')
    ax2.add_patch(search_circle)
    ax2.text(tesla_pos[0]+18, tesla_pos[1]+18, 'Search\nRadius', 
             ha='center', fontsize=9, color='orange')
    
    # Draw all vehicles
    for pos in positions:
        distance = np.linalg.norm(pos - tesla_pos)
        if distance < 25:
            circle = plt.Circle(pos, 2, color='orange', alpha=0.8)
            ax2.add_patch(circle)
            ax2.plot([tesla_pos[0], pos[0]], [tesla_pos[1], pos[1]], 
                    'orange', alpha=0.6, linewidth=2)
        else:
            circle = plt.Circle(pos, 2, color='lightgray', alpha=0.4)
            ax2.add_patch(circle)
    
    # Draw Tesla
    tesla_circle = plt.Circle(tesla_pos, 2.5, color='red', alpha=0.8)
    ax2.add_patch(tesla_circle)
    ax2.text(tesla_pos[0], tesla_pos[1]-6, 'TESLA', ha='center', 
             fontweight='bold', fontsize=10)
    
    plt.tight_layout()
    plt.savefig(save_path('quadtree_comparison.png'), dpi=300, bbox_inches='tight')
    print("Saved: quadtree_comparison.png ->", DESKTOP)
    plt.close()


def plot_performance_graphs():
    """Create performance comparison graphs from CSV data"""
    
    # Read performance data
    df = pd.read_csv(save_path('performance_data.csv'))
    
    fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(16, 12))
    
    # Graph 1: Number of Checks Comparison
    ax1.plot(df['NumVehicles'], df['BruteForceChecks'], 'ro-', 
             linewidth=2, markersize=8, label='Brute Force')
    ax1.plot(df['NumVehicles'], df['QuadtreeChecks'], 'go-', 
             linewidth=2, markersize=8, label='Quadtree')
    ax1.set_xlabel('Number of Vehicles', fontsize=12, fontweight='bold')
    ax1.set_ylabel('Number of Collision Checks', fontsize=12, fontweight='bold')
    ax1.set_title('Collision Checks: Brute Force vs Quadtree', 
                  fontsize=14, fontweight='bold')
    ax1.legend(fontsize=11)
    ax1.grid(True, alpha=0.3)
    ax1.set_yscale('log')
    
    # Graph 2: Speedup Factor
    speedup = df['BruteForceChecks'] / df['QuadtreeChecks']
    ax2.bar(df['NumVehicles'].astype(str), speedup, color='steelblue', alpha=0.8)
    ax2.set_xlabel('Number of Vehicles', fontsize=12, fontweight='bold')
    ax2.set_ylabel('Speedup Factor (x times faster)', fontsize=12, fontweight='bold')
    ax2.set_title('Quadtree Performance Advantage', fontsize=14, fontweight='bold')
    ax2.grid(True, alpha=0.3, axis='y')
    
    for i, v in enumerate(speedup):
        ax2.text(i, v + 50, f'{v:.0f}x', ha='center', fontweight='bold')
    
    # Graph 3: Time Complexity Comparison
    ax3.plot(df['NumVehicles'], df['BruteForceTime_us'], 'r^-', 
             linewidth=2, markersize=8, label='Brute Force O(n²)')
    ax3.plot(df['NumVehicles'], df['QuadtreeTime_us'], 'g^-', 
             linewidth=2, markersize=8, label='Quadtree O(log n)')
    ax3.set_xlabel('Number of Vehicles', fontsize=12, fontweight='bold')
    ax3.set_ylabel('Execution Time (microseconds)', fontsize=12, fontweight='bold')
    ax3.set_title('Actual Execution Time Comparison', fontsize=14, fontweight='bold')
    ax3.legend(fontsize=11)
    ax3.grid(True, alpha=0.3)
    
    # Graph 4: Efficiency
    efficiency_brute = df['BruteForceChecks'] / df['NumVehicles']
    efficiency_quad = df['QuadtreeChecks'] / df['NumVehicles']
    
    x = np.arange(len(df))
    width = 0.35
    
    ax4.bar(x - width/2, efficiency_brute, width, label='Brute Force', 
            color='coral', alpha=0.8)
    ax4.bar(x + width/2, efficiency_quad, width, label='Quadtree', 
            color='lightgreen', alpha=0.8)
    ax4.set_xlabel('Number of Vehicles', fontsize=12, fontweight='bold')
    ax4.set_ylabel('Checks per Vehicle', fontsize=12, fontweight='bold')
    ax4.set_title('Efficiency: Checks per Vehicle', fontsize=14, fontweight='bold')
    ax4.set_xticks(x)
    ax4.set_xticklabels(df['NumVehicles'])
    ax4.legend(fontsize=11)
    ax4.grid(True, alpha=0.3, axis='y')
    
    plt.tight_layout()
    plt.savefig(save_path('performance_analysis.png'), dpi=300, bbox_inches='tight')
    print("Saved: performance_analysis.png ->", DESKTOP)
    plt.close()


def create_collision_scenario_diagram():
    """Create a visual diagram of a collision avoidance scenario"""
    
    fig, ax = plt.subplots(figsize=(14, 10))
    
    lane_width = 3.5
    for i in range(4):
        y = i * lane_width
        if i > 0:
            ax.plot([0, 100], [y, y], 'white', linewidth=2, linestyle='--', alpha=0.5)
    
    ax.set_xlim(-5, 105)
    ax.set_ylim(-2, 15)
    ax.set_aspect('equal')
    ax.set_facecolor('#2d2d2d')
    ax.set_title('Tesla Autopilot Collision Avoidance Scenario', 
                 fontsize=16, fontweight='bold', pad=20)
    ax.set_xlabel('Distance (meters)', fontsize=12, fontweight='bold')
    ax.set_ylabel('Lane Position', fontsize=12, fontweight='bold')
    
    tesla = patches.FancyBboxPatch((40, 3.5), 4, 2.5, 
                                   boxstyle="round,pad=0.1", 
                                   edgecolor='red', facecolor='darkred', linewidth=3)
    ax.add_patch(tesla)
    ax.text(42, 5, 'TESLA\n70 mph', ha='center', va='center', 
            color='white', fontweight='bold', fontsize=10)
    
    car1 = patches.FancyBboxPatch((38, 7), 4, 2.5, 
                                  boxstyle="round,pad=0.1",
                                  edgecolor='orange', facecolor='darkorange', linewidth=3)
    ax.add_patch(car1)
    ax.text(40, 8.25, 'Vehicle #2\n(blind spot)', ha='center', va='center', 
            color='white', fontweight='bold', fontsize=9)
    
    car2 = patches.FancyBboxPatch((50, 3.5), 4, 2.5, 
                                  boxstyle="round,pad=0.1",
                                  edgecolor='yellow', facecolor='gold', linewidth=2)
    ax.add_patch(car2)
    ax.text(52, 5, 'Vehicle #3\n45 mph', ha='center', va='center', 
            color='black', fontweight='bold', fontsize=9)
    
    car3 = patches.FancyBboxPatch((70, 3.5), 4, 2.5, 
                                  boxstyle="round,pad=0.1",
                                  edgecolor='lightgreen', facecolor='green', linewidth=2)
    ax.add_patch(car3)
    ax.text(72, 5, 'Vehicle #4\n60 mph', ha='center', va='center', 
            color='white', fontweight='bold', fontsize=9)
    
    critical_zone = patches.Circle((42, 5), 8, color='red', alpha=0.1)
    ax.add_patch(critical_zone)
    warning_zone = patches.Circle((42, 5), 15, color='orange', alpha=0.08)
    ax.add_patch(warning_zone)
    safe_zone = patches.Circle((42, 5), 25, color='green', alpha=0.05)
    ax.add_patch(safe_zone)
    
    ax.annotate('', xy=(40, 8), xytext=(42, 6.5),
                arrowprops=dict(arrowstyle='->', color='orange', lw=2))
    ax.text(35, 9, 'WARNING\nTTC: 2.3s', fontsize=10, 
            bbox=dict(boxstyle='round', facecolor='orange', alpha=0.8))
    
    ax.annotate('', xy=(52, 5), xytext=(46, 5),
                arrowprops=dict(arrowstyle='->', color='yellow', lw=2))
    ax.text(48, 2, 'MONITOR\nTTC: 4.5s', fontsize=10,
            bbox=dict(boxstyle='round', facecolor='yellow', alpha=0.8))
    
    legend_elements = [
        patches.Patch(facecolor='red', alpha=0.3, label='Critical Zone (<8m)'),
        patches.Patch(facecolor='orange', alpha=0.3, label='Warning Zone (8-15m)'),
        patches.Patch(facecolor='green', alpha=0.3, label='Safe Zone (>15m)')
    ]
    ax.legend(handles=legend_elements, loc='upper right', fontsize=10)
    
    decision_text = ("AUTOPILOT DECISION:\n"
                    "X Lane change BLOCKED\n"
                    "✓ Maintain current lane\n"
                    "✓ Gradual deceleration")
    ax.text(15, 12, decision_text, fontsize=11, 
            bbox=dict(boxstyle='round', facecolor='lightblue', alpha=0.9),
            verticalalignment='top', fontweight='bold')
    
    plt.tight_layout()
    plt.savefig(save_path('collision_scenario.png'), dpi=300, bbox_inches='tight')
    print("Saved: collision_scenario.png ->", DESKTOP)
    plt.close()


def create_algorithm_flowchart():
    """Create a visual flowchart of the collision detection algorithm"""
    
    fig, ax = plt.subplots(figsize=(12, 14))
    ax.set_xlim(0, 10)
    ax.set_ylim(0, 16)
    ax.axis('off')
    
    ax.text(5, 15.5, 'Tesla Autopilot Collision Detection Algorithm', 
            ha='center', fontsize=16, fontweight='bold')
    
    def add_box(x, y, width, height, text, color='lightblue'):
        box = patches.FancyBboxPatch((x-width/2, y-height/2), width, height,
                                     boxstyle="round,pad=0.1", 
                                     edgecolor='black', facecolor=color, linewidth=2)
        ax.add_patch(box)
        ax.text(x, y, text, ha='center', va='center', fontsize=10, fontweight='bold')
    
    def add_arrow(x1, y1, x2, y2):
        ax.annotate('', xy=(x2, y2), xytext=(x1, y1),
                   arrowprops=dict(arrowstyle='->', lw=2, color='black'))
    
    add_box(5, 14, 3, 0.8, '1. SENSE\nGet sensor data', 'lightgreen')
    add_arrow(5, 13.6, 5, 13)
    add_box(5, 12.5, 3, 0.8, '2. DETECT OBJECTS\nIdentify vehicles, pedestrians', 'lightgreen')
    add_arrow(5, 12.1, 5, 11.5)
    add_box(5, 11, 3.5, 0.8, '3. BUILD QUADTREE\nSpatial partitioning', 'yellow')
    add_arrow(5, 10.6, 5, 10)
    add_box(5, 9.5, 3.5, 0.8, '4. QUERY NEARBY\nFind vehicles in search radius', 'yellow')
    add_arrow(5, 9.1, 5, 8.5)
    add_box(5, 8, 3, 0.8, '5. PREDICT MOTION\nCalculate future positions', 'lightyellow')
    add_arrow(5, 7.6, 5, 7)
    add_box(5, 6.5, 3.5, 0.8, '6. COLLISION CHECK\nCalculate time-to-collision', 'lightyellow')
    add_arrow(5, 6.1, 5, 5.5)
    add_box(5, 5, 2.5, 0.8, 'TTC < 1 sec?', 'lightcoral')
    add_arrow(5, 4.6, 3, 4)
    ax.text(4, 4.3, 'YES', fontsize=9, fontweight='bold')
    add_arrow(5, 4.6, 7, 4)
    ax.text(6, 4.3, 'NO', fontsize=9, fontweight='bold')
    
    add_box(3, 3.5, 2, 0.8, 'CRITICAL', 'red')
    add_arrow(3, 3.1, 3, 2.5)
    add_box(3, 2, 2, 0.8, 'EMERGENCY\nBRAKE', 'darkred')
    
    add_box(7, 3.5, 2, 0.8, 'TTC < 2 sec?', 'orange')
    add_arrow(7, 3.1, 5.5, 2.5)
    ax.text(6.5, 2.8, 'YES', fontsize=9, fontweight='bold')
    add_arrow(7, 3.1, 8.5, 2.5)
    ax.text(7.5, 2.8, 'NO', fontsize=9, fontweight='bold')
    
    add_box(5.5, 2, 1.5, 0.8, 'DANGER', 'orange')
    add_arrow(5.5, 1.6, 5.5, 1)
    add_box(5.5, 0.5, 1.5, 0.8, 'HARD\nBRAKE', 'darkorange')
    
    add_box(8.5, 2, 1.5, 0.8, 'TTC < 3 sec?', 'yellow')
    add_arrow(8.5, 1.6, 8.5, 1)
    ax.text(8.3, 1.3, 'YES', fontsize=9, fontweight='bold')
    add_box(8.5, 0.5, 1.5, 0.8, 'WARNING\nSlow down', 'yellow')
    
    plt.tight_layout()
    plt.savefig(save_path('algorithm_flowchart.png'), dpi=300, bbox_inches='tight')
    print("Saved: algorithm_flowchart.png ->", DESKTOP)
    plt.close()


def create_data_structure_diagram():
    """Create a visual diagram of the quadtree data structure"""
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 7))
    
    ax1.set_title('Quadtree Spatial Representation', fontsize=14, fontweight='bold')
    ax1.set_xlim(0, 100)
    ax1.set_ylim(0, 100)
    ax1.set_aspect('equal')
    ax1.set_xlabel('X coordinate', fontsize=11)
    ax1.set_ylabel('Y coordinate', fontsize=11)
    
    ax1.plot([50, 50], [0, 100], 'blue', linewidth=3, label='Level 1')
    ax1.plot([0, 100], [50, 50], 'blue', linewidth=3)
    ax1.plot([75, 75], [50, 100], 'green', linewidth=2, label='Level 2')
    ax1.plot([50, 100], [75, 75], 'green', linewidth=2)
    ax1.plot([87.5, 87.5], [75, 100], 'red', linewidth=1.5, label='Level 3')
    ax1.plot([75, 100], [87.5, 87.5], 'red', linewidth=1.5)
    
    vehicles = [
        (25, 25, 'blue'), (30, 70, 'blue'), (70, 30, 'green'),
        (65, 80, 'green'), (80, 90, 'red'), (90, 95, 'red')
    ]
    
    for x, y, color in vehicles:
        circle = plt.Circle((x, y), 2, color=color, alpha=0.7)
        ax1.add_patch(circle)
    
    ax1.text(25, 75, 'NW', ha='center', fontsize=12, fontweight='bold')
    ax1.text(75, 75, 'NE', ha='center', fontsize=12, fontweight='bold')
    ax1.text(25, 25, 'SW', ha='center', fontsize=12, fontweight='bold')
    ax1.text(75, 25, 'SE', ha='center', fontsize=12, fontweight='bold')
    ax1.legend(loc='upper left')
    ax1.grid(True, alpha=0.2)
    
    ax2.set_title('Quadtree Data Structure', fontsize=14, fontweight='bold')
    ax2.set_xlim(0, 10)
    ax2.set_ylim(0, 10)
    ax2.axis('off')
    
    def draw_node(x, y, label, vehicles_count=0):
        circle = plt.Circle((x, y), 0.5, color='lightblue', ec='black', linewidth=2)
        ax2.add_patch(circle)
        ax2.text(x, y+0.1, label, ha='center', fontweight='bold', fontsize=9)
        if vehicles_count > 0:
            ax2.text(x, y-0.25, f'{vehicles_count} cars', ha='center', fontsize=7)
    
    def draw_edge(x1, y1, x2, y2):
        ax2.plot([x1, x2], [y1, y2], 'black', linewidth=1.5)
    
    draw_node(5, 9, 'ROOT')
    draw_edge(5, 8.5, 2, 7); draw_edge(5, 8.5, 4, 7)
    draw_edge(5, 8.5, 6, 7); draw_edge(5, 8.5, 8, 7)
    draw_node(2, 6.5, 'NW', 2); draw_node(4, 6.5, 'NE')
    draw_node(6, 6.5, 'SW', 1); draw_node(8, 6.5, 'SE', 1)
    
    draw_edge(4, 6, 3, 4.5); draw_edge(4, 6, 3.5, 4.5)
    draw_edge(4, 6, 4.5, 4.5); draw_edge(4, 6, 5, 4.5)
    draw_node(3, 4, 'NE-NW', 0); draw_node(3.5, 4, 'NE-NE')
    draw_node(4.5, 4, 'NE-SW', 0); draw_node(5, 4, 'NE-SE', 1)
    
    draw_edge(3.5, 3.5, 2.5, 2); draw_edge(3.5, 3.5, 3, 2)
    draw_edge(3.5, 3.5, 4, 2); draw_edge(3.5, 3.5, 4.5, 2)
    draw_node(2.5, 1.5, 'NW', 0); draw_node(3, 1.5, 'NE', 1)
    draw_node(4, 1.5, 'SW', 0); draw_node(4.5, 1.5, 'SE', 1)
    
    legend_text = ("Each node:\n"
                  "• Represents region\n"
                  "• Max 4 vehicles\n"
                  "• Subdivides if full")
    ax2.text(7.5, 3, legend_text, fontsize=9,
            bbox=dict(boxstyle='round', facecolor='lightyellow'))
    
    plt.tight_layout()
    plt.savefig(save_path('data_structure.png'), dpi=300, bbox_inches='tight')
    print("Saved: data_structure.png ->", DESKTOP)
    plt.close()


# ==================== MAIN ====================

if __name__ == '__main__':
    print("\n" + "="*60)
    print("  GENERATING VISUALIZATIONS")
    print("="*60 + "\n")
    print(f"Output folder: {DESKTOP}\n")

    print("Creating visualizations...")
    plot_quadtree_demo()
    # Note: plot_performance_graphs() needs performance_data.csv in the repository root
    # plot_performance_graphs()
    create_collision_scenario_diagram()
    create_algorithm_flowchart()
    create_data_structure_diagram()
    
    print("\n" + "="*60)
    print("  ALL VISUALIZATIONS GENERATED SUCCESSFULLY!")
    print("="*60)
    print("\nGenerated files saved to outputs/:")
    print("  1. quadtree_comparison.png")
    print("  2. collision_scenario.png")
    print("  3. algorithm_flowchart.png")
    print("  4. data_structure.png")
    print("\n  Note: performance_analysis.png requires performance_data.csv in the repository root")
    print()