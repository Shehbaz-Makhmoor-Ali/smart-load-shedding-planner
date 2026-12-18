# Smart Load-Shedding Planner

A C++ Data Structures and Algorithms project that simulates electricity distribution across multiple areas, manages limited power supply, prioritizes essential services, handles power-line failures, and records electricity availability over time.

The project combines four members' implementations into one integrated application with an interactive **Dear ImGui dashboard**.

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Objectives](#2-objectives)
3. [System Features](#3-system-features)
4. [System Architecture](#4-system-architecture)
5. [Team Contributions](#5-team-contributions)
6. [Data Structures and Algorithms](#6-data-structures-and-algorithms)
7. [Simulation Workflow](#7-simulation-workflow)
8. [Project Structure](#8-project-structure)
9. [Technologies and Dependencies](#9-technologies-and-dependencies)
10. [Installation and Setup](#10-installation-and-setup)
11. [Building the Project](#11-building-the-project)
12. [Running the Application](#12-running-the-application)
13. [Running Tests](#13-running-tests)
14. [Input Data Files](#14-input-data-files)
15. [Usage Log and Reports](#15-usage-log-and-reports)
16. [Controls and Dashboard](#16-controls-and-dashboard)
17. [Integration Design](#17-integration-design)
18. [Limitations and Future Improvements](#18-limitations-and-future-improvements)

---

# 1. Project Overview

Electricity distribution systems must balance limited power generation with the electricity demands of different areas. During periods of insufficient supply, some areas may experience load shedding.

The **Smart Load-Shedding Planner** provides a simplified simulation of this problem using fundamental data structures and algorithms implemented in C++.

The system models:

- A power generation source.
- Multiple electricity-consuming areas.
- Connections between areas through transmission lines.
- Different priority levels for electricity consumers.
- Limited electricity supply.
- Transmission-line failures and repairs.
- Hourly power allocation and outage records.

The application calculates which areas can receive electricity based on network connectivity, available supply, and priority. It also provides controls for simulating failures, changing supply, manually overriding power allocation, and reviewing historical outage information.

The project demonstrates how data structures and algorithms can solve a practical resource-allocation and network-management problem.

# 2. Objectives

The primary objectives are:

- Apply Data Structures and Algorithms to a practical electricity distribution problem.
- Represent an electricity distribution network using a graph.
- Determine network connectivity using Breadth-First Search.
- Calculate a minimum-cost network plan using Kruskal's algorithm.
- Allocate limited electricity using a priority-based scheduling algorithm.
- Manage failed transmission lines through a repair queue.
- Maintain searchable area information using a hash table.
- Store hourly electricity records using an AVL tree.
- Rank areas according to their accumulated power outages using Merge Sort.
- Provide an interactive graphical dashboard.
- Integrate the work of all four team members into one working application.

# 3. System Features

## 3.1 Electricity Network Management

- Represents areas as graph vertices.
- Represents transmission lines as graph edges.
- Tracks whether transmission lines are operational.
- Determines which areas are reachable from the power plant.
- Identifies disconnected areas following line failures.
- Calculates a minimum-cost spanning tree for network planning.

## 3.2 Smart Power Allocation

- Supports limited electricity supply.
- Considers area priority and electricity demand.
- Allocates available supply using a priority-based scheduler.
- Tracks powered and unpowered areas.
- Updates waiting time and outage duration.

## 3.3 Failure and Repair Management

- Allows transmission lines to be marked as failed.
- Recalculates network connectivity after failures.
- Adds failed lines to a repair queue.
- Repairs failed lines in queue order.
- Updates the electricity distribution network after repairs.

## 3.4 Simulation Controls

- Run and pause the simulation.
- Advance the simulation by one hour.
- Change the available electricity supply.
- Force an individual area ON or OFF.
- Fail a selected transmission line.
- Repair the next failed transmission line.
- Undo supported previous operations.

## 3.5 Historical Records and Reporting

- Records hourly power allocation.
- Tracks whether an area was powered.
- Records network reachability.
- Stores electricity demand.
- Calculates accumulated hours without power.
- Ranks areas according to outage duration.
- Saves usage information to a CSV file.

## 3.6 Interactive Dashboard

The application includes a graphical dashboard built using Dear ImGui and GLFW.

Its main sections include:

- Overview
- Grid Network
- Operations
- Reports

The interface provides real-time information about the electricity network and simulation.

# 4. System Architecture

The project follows a modular architecture in which each team member implements a specific part of the system.

The integrated application communicates through a central `Simulation` interface.

```text
                 SMART LOAD-SHEDDING PLANNER
                             |
             +---------------+---------------+
             |               |               |
         Member A        Member B        Member C
             |               |               |
        Grid Network    Power Scheduler   Records System
             |               |               |
             +---------------+---------------+
                             |
                       Member D
                             |
                    Simulation Facade
                             |
                    Dear ImGui Dashboard
                             |
                  User Interaction and Reports
```

### Main Components

| Component | Responsibility |
|---|---|
| Grid | Electricity network representation |
| DSU | Efficient connected-component management |
| Scheduler | Priority-based electricity allocation |
| MaxHeap | Scheduling based on calculated priority scores |
| RepairQueue | First-in, first-out repair management |
| HashTable | Fast area-name lookup |
| AVLTree | Organized hourly record storage |
| MergeSort | Ranking areas by outage duration |
| Records | CSV loading, storage, searching, and reporting |
| ActionStack | Undo support |
| Simulation | Central simulation and integration layer |
| Dear ImGui Dashboard | Graphical user interface |

# 5. Team Contributions

The project is divided into four main responsibilities.

## Member A — Grid and Network Management

**Primary responsibility:** Electricity distribution network.

Implemented components:

- Graph representation of the electricity network.
- Area and transmission-line management.
- Breadth-First Search (BFS).
- Disconnected-area detection.
- Disjoint Set Union (DSU).
- Kruskal's Minimum Spanning Tree algorithm.
- Minimum-cost network planning.

Main files:

```text
include/
    grid.h
    types.h

src/grid/
    grid.cpp
    dsu.cpp

tests/
    test_grid.cpp
    test_dsu.cpp
```

### Responsibilities

1. Represent electricity distribution areas as vertices.
2. Represent transmission lines as edges.
3. Maintain operational and failed transmission lines.
4. Determine which areas are reachable from the source.
5. Calculate a minimum-cost spanning tree using Kruskal's algorithm.

## Member B — Scheduling and Power Allocation

**Primary responsibility:** Electricity allocation and repair scheduling.

Implemented components:

- Max Heap.
- Priority-based scheduling.
- Repair Queue.
- Electricity allocation logic.
- Waiting-time and priority calculations.

Main files:

```text
include/
    scheduler.h

src/scheduler/
    heap.cpp
    queue.cpp
    scheduler.cpp

tests/
    test_heap.cpp
    test_queue.cpp
    test_scheduler.cpp
```

### Responsibilities

1. Calculate scheduling scores for electricity-consuming areas.
2. Prioritize areas according to their importance and waiting time.
3. Allocate available electricity according to demand and supply.
4. Track which areas receive electricity.
5. Maintain failed transmission-line repair requests in a queue.

## Member C — Records and Data Management

**Primary responsibility:** Data storage, searching, and reporting.

Implemented components:

- Hash Table.
- AVL Tree.
- CSV Loader.
- Merge Sort.
- Records management.

Main files:

```text
include/
    records.h
    hour_record.h
    hash_table.h
    avl_tree.h
    csv_loader.h
    merge_sort.h

src/records/
    avl_tree.cpp
    csv_loader.cpp
    hash_table.cpp
    merge_sort.cpp
    records.cpp

tests/
    test_avl_tree.cpp
    test_csv_loader.cpp
    test_hash_table.cpp
    test_merge_sort.cpp
    test_records.cpp
```

### Responsibilities

1. Load electricity distribution areas from CSV files.
2. Load transmission-line information.
3. Search areas using a hash table.
4. Store hourly electricity records using an AVL tree.
5. Retrieve records for selected hours.
6. Rank areas according to their accumulated outage hours.
7. Save usage information to CSV files.

## Member D — Dashboard and System Integration

**Primary responsibility:** Graphical interface and integration of all modules.

Implemented components:

- Dear ImGui graphical dashboard.
- GLFW window and rendering integration.
- Central Simulation facade.
- Integration of grid, scheduler, and records modules.
- Action Stack for undo functionality.
- Interactive simulation controls.
- Network visualization.
- Hourly usage-log persistence.

Main files:

```text
include/
    action_stack.h
    simulation.h

src/ui/
    action_stack.cpp
    fake_simulation.cpp
    imgui_dashboard.cpp

tests/
    test_action_stack.cpp
    test_simulation.cpp
```

### Responsibilities

1. Create the graphical dashboard.
2. Connect the dashboard to the simulation backend.
3. Integrate all three other members' modules.
4. Provide interactive electricity management controls.
5. Display network status and power allocation.
6. Support simulation operations and undo functionality.
7. Save simulation records.
8. Ensure the complete application works as one integrated system.

# 6. Data Structures and Algorithms

The project demonstrates several important data structures and algorithms.

| Data Structure / Algorithm | Application |
|---|---|
| Graph | Models the electricity distribution network |
| Breadth-First Search | Determines reachable areas |
| Disjoint Set Union | Manages connected components |
| Kruskal's Algorithm | Finds a minimum-cost spanning tree |
| Max Heap | Supports priority-based scheduling |
| Queue | Manages transmission-line repairs |
| Hash Table | Searches areas by name |
| AVL Tree | Stores and retrieves hourly records |
| Merge Sort | Ranks areas by outage duration |
| Stack | Supports undo operations |

## 6.1 Graph

The electricity distribution network is represented as a graph.

- Vertices represent areas.
- Edges represent transmission lines.
- Each line has operational status and associated information.

The graph allows the application to model the physical connectivity of the electricity network.

## 6.2 Breadth-First Search (BFS)

BFS determines which areas are reachable from the power plant.

It traverses operational transmission lines and identifies disconnected areas.

**Time complexity:** \(O(V+E)\)

Where:

- \(V\) = number of vertices.
- \(E\) = number of edges.

## 6.3 Disjoint Set Union (DSU)

DSU efficiently manages connected components.

It is used by Kruskal's algorithm to determine whether adding an edge would create a cycle.

With path compression and union by rank or size, its amortized operations are nearly constant time.

## 6.4 Kruskal's Algorithm

Kruskal's algorithm calculates a minimum-cost spanning tree.

The algorithm:

1. Sorts transmission lines by construction cost.
2. Considers lines in increasing cost order.
3. Uses DSU to check whether the endpoints belong to different components.
4. Adds eligible lines to the spanning tree.
5. Stops when the spanning tree is complete.

**Typical time complexity:** \(O(E\log E)\)

## 6.5 Max Heap

The Max Heap supports priority-based electricity scheduling.

Areas are evaluated using scheduling scores that consider priority and waiting time.

The scheduler selects higher-scoring areas first, subject to available electricity supply.

**Typical insertion and removal complexity:** \(O(\log n)\)

## 6.6 Repair Queue

A queue manages failed transmission lines.

The repair system uses FIFO (First In, First Out) ordering.

The oldest pending repair request is considered first.

**Typical enqueue and dequeue complexity:** \(O(1)\)

## 6.7 Hash Table

The Hash Table supports efficient area-name searching.

It stores area names and their corresponding identifiers.

This allows the records system to locate areas without repeatedly scanning the complete area collection.

Average-case lookup complexity is typically \(O(1)\), depending on collisions and implementation.

## 6.8 AVL Tree

The AVL Tree stores hourly electricity records.

It maintains balance through rotations after insertions, allowing efficient searching and retrieval.

**Search, insertion, and deletion complexity:** \(O(\log n)\)

## 6.9 Merge Sort

Merge Sort is used to rank areas according to their accumulated hours without electricity.

The system can produce an ordered list of areas based on outage duration.

**Time complexity:** \(O(n\log n)\)

## 6.10 Stack

The Action Stack stores reversible simulation operations.

Supported operations include:

- Supply changes.
- Transmission-line failures.
- Transmission-line repairs.
- Manual power overrides.

The stack follows LIFO (Last In, First Out) ordering.

# 7. Simulation Workflow

The application follows a sequence of operations to simulate electricity distribution.

### Step 1 — Load Network Data

The system loads:

- Electricity distribution areas.
- Transmission-line connections.
- Area identifiers.
- Electricity demand and priority information.

### Step 2 — Initialize the Network

The grid is constructed using the loaded data.

The power plant is used as the source for network reachability calculations.

### Step 3 — Calculate Connectivity

BFS determines which areas are reachable through operational transmission lines.

Disconnected areas cannot receive electricity through the network.

### Step 4 — Allocate Electricity

The scheduler evaluates reachable areas and their electricity requirements.

Available supply is allocated according to the scheduling algorithm.

### Step 5 — Update Simulation State

The system updates:

- Powered status.
- Reachability.
- Waiting time.
- Accumulated hours without electricity.
- Current simulation hour.

### Step 6 — Record Results

Hourly records are stored in the records system.

The usage log is saved to:

```text
data/usage_log.csv
```

### Step 7 — Handle Failures and Repairs

When a transmission line fails:

1. Its operational status changes.
2. The network connectivity is recalculated.
3. A repair request is added to the queue.
4. The scheduler recalculates electricity allocation.

When a repair is performed, the transmission line becomes operational again and connectivity is recalculated.

# 8. Project Structure

The main project structure is:

```text
Smart_LoadShedding_Planner/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── data/
│   ├── areas.csv
│   ├── lines.csv
│   └── usage_log.csv
│
├── external/
│   ├── glfw/
│   └── imgui/
│
├── include/
│   ├── action_stack.h
│   ├── avl_tree.h
│   ├── csv_loader.h
│   ├── grid.h
│   ├── hash_table.h
│   ├── hour_record.h
│   ├── merge_sort.h
│   ├── records.h
│   ├── scheduler.h
│   ├── simulation.h
│   └── types.h
│
├── src/
│   ├── grid/
│   │   ├── dsu.cpp
│   │   └── grid.cpp
│   │
│   ├── scheduler/
│   │   ├── heap.cpp
│   │   ├── queue.cpp
│   │   └── scheduler.cpp
│   │
│   ├── records/
│   │   ├── avl_tree.cpp
│   │   ├── csv_loader.cpp
│   │   ├── hash_table.cpp
│   │   ├── merge_sort.cpp
│   │   └── records.cpp
│   │
│   └── ui/
│       ├── action_stack.cpp
│       ├── fake_simulation.cpp
│       └── imgui_dashboard.cpp
│
└── tests/
    ├── test_action_stack.cpp
    ├── test_simulation.cpp
    ├── test_dsu.cpp
    ├── test_grid.cpp
    ├── test_heap.cpp
    ├── test_queue.cpp
    ├── test_scheduler.cpp
    ├── test_avl_tree.cpp
    ├── test_csv_loader.cpp
    ├── test_hash_table.cpp
    ├── test_merge_sort.cpp
    └── test_records.cpp
```

*Note: `usage_log.csv` is generated by the application at runtime and may not exist until the simulation is run.*

# 9. Technologies and Dependencies

| Technology | Purpose |
|---|---|
| C++17 | Main programming language |
| CMake | Build configuration and project management |
| Dear ImGui | Graphical user interface |
| GLFW | Window creation and input handling |
| OpenGL | Dashboard rendering |
| MinGW-w64 / GCC | C and C++ compiler |
| CTest | Automated testing |

The project includes GLFW and Dear ImGui in the `external/` directory.

This allows the required GUI dependencies to be built from the project repository without requiring a separate system-wide installation of these libraries.

# 10. Installation and Setup

## Prerequisites

For the Windows development setup, install:

1. Git
2. CMake
3. MinGW-w64 GCC/G++
4. Visual Studio Code (optional)

Make sure the compiler and CMake are available in the system PATH, or provide their full paths when configuring the project.

Verify the installations:

```powershell
cmake --version
g++ --version
gcc --version
```

## Clone the Repository

```powershell
git clone https://github.com/Shehbaz-Makhmoor-Ali/smart-load-shedding-planner.git
```

Enter the project directory:

```powershell
cd smart-load-shedding-planner
```

# 11. Building the Project

The project uses CMake to configure and compile the application.

### Configure

For the MinGW-w64 environment used during development:

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_MAKE_PROGRAM="C:/msys64/ucrt64/bin/mingw32-make.exe" `
  -DCMAKE_C_COMPILER="C:/msys64/ucrt64/bin/gcc.exe" `
  -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe"
```

If MinGW and CMake are already configured in PATH, a shorter configuration command may be used:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

### Compile

```powershell
cmake --build build -j 4
```

The main executable is generated at:

```text
build/SmartLoadSheddingGUI.exe
```

# 12. Running the Application

After successfully building the project, run:

```powershell
.\build\SmartLoadSheddingGUI.exe
```

Run the executable from the project root directory so that the relative paths to the CSV data files resolve correctly.

# 13. Running Tests

The project includes 12 automated test suites covering the four members' contributions and the integrated simulation.

### Run All Tests

After building:

```powershell
ctest --test-dir build --output-on-failure
```

### Build and Test Together

```powershell
cmake --build build -j 4

ctest --test-dir build --output-on-failure
```

### Test Coverage

| Test Suite | Tested Component |
|---|---|
| ActionStackTests | Undo operation stack |
| SimulationTests | Integrated simulation |
| DSUTests | Disjoint Set Union |
| GridTests | Electricity network |
| HeapTests | Max Heap |
| QueueTests | Repair Queue |
| SchedulerTests | Power allocation |
| AVLTreeTests | AVL Tree |
| CSVLoaderTests | CSV data loading |
| HashTableTests | Area-name lookup |
| MergeSortTests | Sorting and ranking |
| RecordsTests | Records management |

All 12 test suites passed in the integration test run performed during development.

**Latest verified result: 12/12 tests passed (100%).**

# 14. Input Data Files

The application uses CSV files to initialize the electricity distribution network.

## 14.1 areas.csv

Contains information about electricity-consuming areas and the power plant.

The file provides the area information required to initialize the network and simulation.

Typical fields include:

- Area identifier.
- Area name.
- Priority.
- Electricity demand.
- Graphical position information.

## 14.2 lines.csv

Contains the transmission-line connections between areas.

The file provides the information required to construct the electricity distribution graph.

Typical information includes:

- Starting area.
- Destination area.
- Line cost.
- Operational information, where defined by the data format.

The CSV loader validates and processes these files before the simulation starts.

# 15. Usage Log and Reports

The application records electricity distribution information for each simulated hour.

The generated file is:

```text
data/usage_log.csv
```

The usage log contains the following columns:

| Column | Description |
|---|---|
| hour | Simulation hour |
| areaId | Area identifier |
| powered | Whether the area received electricity |
| reachable | Whether the area was connected to the power source |
| demandMW | Electricity demand in megawatts |

Example:

```csv
hour,areaId,powered,reachable,demandMW
1,1,1,1,10
1,2,1,1,6
1,3,1,1,8
1,4,1,1,9
```

The records system can retrieve information by hour and area, calculate outage duration, and rank areas based on their accumulated hours without electricity.

The application saves the usage log during simulation and when the dashboard closes.

# 16. Controls and Dashboard

The graphical interface provides an interactive environment for controlling and monitoring the simulation.

## Overview

Displays important simulation information, including network and power-distribution status.

## Grid Network

Displays the electricity distribution network visually.

Users can inspect areas and transmission-line connections and observe changes caused by network failures and repairs.

## Operations

Provides controls for managing the simulation:

| Control | Function |
|---|---|
| Run | Starts the simulation |
| Pause | Pauses automatic simulation |
| Next Hour | Advances simulation by one hour |
| Undo | Reverses a supported previous operation |
| Supply Slider | Changes available electricity supply |
| Force ON | Manually forces an area to receive power |
| Force OFF | Manually forces an area to remain without power |
| Fail Line | Simulates a transmission-line failure |
| Repair Next | Repairs the next pending failed line |

## Reports

Displays information about accumulated outages and area rankings.

The reports help identify areas that have experienced longer periods without electricity.

# 17. Integration Design

The project uses a central `Simulation` class as a facade between the graphical interface and the underlying data structures.

The dashboard does not directly manipulate the internal implementation of the grid, scheduler, or records modules.

Instead, it communicates through the simulation interface.

This separation provides several benefits:

- Independent module development.
- Clear responsibilities between team members.
- Reduced dependency between the graphical interface and algorithms.
- Easier testing of the simulation without launching the GUI.
- Easier maintenance and future development.

The Action Stack provides undo support for supported operations, while the simulation coordinates network updates, electricity allocation, and record creation.

# 18. Limitations and Future Improvements

The current application is an educational simulation of electricity distribution rather than a production-grade electrical grid management system.

Potential future improvements include:

1. Dynamic electricity demand based on time and consumption patterns.
2. More realistic transmission-line capacity constraints.
3. Advanced load-balancing and optimization algorithms.
4. Persistent simulation history across multiple sessions.
5. Exportable analytical reports.
6. More detailed network failure analysis.
7. Improved scheduling policies and fairness measurements.
8. Support for larger electricity distribution networks.
9. Additional graphical charts and historical comparisons.
10. A more advanced simulation of generation and transmission constraints.

---

## Academic Project Information

**Project:** Smart Load-Shedding Planner  
**Language:** C++17  
**Core Subject:** Data Structures and Algorithms  
**Interface:** Dear ImGui  
**Build System:** CMake  
**Architecture:** Modular four-member team implementation  

The project demonstrates the practical application of graphs, heaps, queues, hash tables, AVL trees, sorting algorithms, stacks, and algorithmic scheduling in an integrated electricity load-management simulation.

---

*Developed as a collaborative academic project by four team members.*
