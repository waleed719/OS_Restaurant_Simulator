# Multi-Process Restaurant Simulator

> **OS Lab Project** — Process Synchronization & Scheduling

A C++17 multi-process restaurant simulator with an ImGui graphical interface, demonstrating process synchronization (mutexes, semaphores, condition variables) and scheduling algorithms (FCFS, SJF, Priority).

## 📋 Features

- **Multi-threaded simulation**: Each customer and chef runs as a separate thread (process)
- **Process synchronization**: Mutex-protected shared resources, semaphore-controlled seating, condition variable signaling
- **Scheduling algorithms**: FCFS, SJF, and Priority-based order processing with live comparison
- **Real-time GUI**: ImGui-based visualization with dockable panels
- **Restaurant floor plan**: 2D visual representation with color-coded customers and kitchen
- **Statistics dashboard**: Timing breakdown, utilization metrics, and scheduling evaluation
- **Event log**: Filterable, color-coded log showing all synchronization events
- **Extensions**: Multiple chefs, limited seating capacity

## 🏗️ Architecture (MVC)

```
src/
├── model/          # Data structures, business logic, synchronization primitives
│   ├── Menu.h/cpp          # Thread-safe menu (shared resource)
│   ├── Order.h/cpp         # Order queue with mutex + condition variable
│   ├── Customer.h/cpp      # Customer state machine
│   ├── Kitchen.h/cpp       # Kitchen with multiple chef support
│   ├── Scheduler.h/cpp     # FCFS, SJF, Priority strategies
│   └── Logger.h            # Thread-safe event logger
├── controller/     # Thread management, simulation orchestration
│   ├── SimulationController.h/cpp  # Master controller (creates threads)
│   ├── CustomerController.h/cpp    # Customer helpers
│   ├── KitchenController.h/cpp     # Kitchen helpers
│   └── SchedulerController.h/cpp   # Algorithm management
└── view/           # ImGui visualization panels
    ├── MainView.h/cpp              # Dockspace + control panel
    ├── RestaurantView.h/cpp        # 2D floor plan
    ├── OrderQueueView.h/cpp        # Order table
    ├── CustomerStatusView.h/cpp    # Per-customer state
    ├── SchedulingView.h/cpp        # Algorithm comparison
    ├── StatisticsView.h/cpp        # Statistics dashboard
    └── LogView.h/cpp               # Event log
```

## 🔧 Prerequisites

```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake git libglfw3-dev libgl1-mesa-dev

# Fedora
sudo dnf install cmake gcc-c++ glfw-devel mesa-libGL-devel
```

## 🚀 Build & Run

```bash
# Clone the project (if needed)
cd OS_project

# Build
mkdir -p build && cd build
cmake -DCMAKE_CXX_STANDARD=20 ..
make -j$(nproc)

# Run the simulator
./restaurant_sim

# Run tests
./restaurant_tests
```

## 🧪 Testing

The test suite covers:

| Test Suite | Tests | Description |
|-----------|-------|-------------|
| **Scheduler** | 5 | FCFS, SJF, Priority correctness, empty queue, statistics |
| **Synchronization** | 4 | Concurrent insertion, menu access, CV signaling, semaphore limits |
| **Integration** | 3 | Full simulations with various configurations |

## 📊 Scheduling Algorithms

| Algorithm | Selection Criteria | Best For |
|-----------|-------------------|----------|
| **FCFS** | Earliest placed order | Fairness |
| **SJF** | Shortest preparation time | Minimizing average wait |
| **Priority** | Highest priority dishes | VIP/complex order preference |

## 🎮 Usage

1. **Configure**: Set number of customers, chefs, seats, speed, and scheduling algorithm
2. **Start**: Click "Start Simulation" to begin
3. **Observe**: Watch customers flow through states, orders being processed, and statistics updating
4. **Compare**: Run multiple simulations with different algorithms to see performance differences
5. **Analyze**: Review the Scheduling Analysis panel for comparison data

## 📝 License

This project was developed as an Operating Systems lab assignment.
This project uses Dear ImGui (included in external/imgui)

