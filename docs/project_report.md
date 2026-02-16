# Multi-Process Restaurant Simulator: An Operating System Lab Project

## Project Report

**Course:** Operating Systems Laboratory  
**Project Title:** Multi-Process Restaurant Simulator  
**Technology Stack:** C++20, ImGui (GLFW + OpenGL3 backend), CMake  
**Architecture:** Model-View-Controller (MVC)  

---

## Abstract

This report presents the design, implementation, and evaluation of a multi-process restaurant simulator developed as an operating systems laboratory project. The simulator models the lifecycle of customers in a restaurant environment—encompassing arrival, seating, order placement, food preparation, consumption, and departure—using concurrent threads that represent independent processes. The system employs fundamental operating system synchronization primitives including mutexes, counting semaphores, and condition variables to coordinate access to shared resources such as the menu, order queue, and seating capacity. Furthermore, the project implements and evaluates three distinct scheduling algorithms—First Come First Served (FCFS), Shortest Job First (SJF), and Priority-based scheduling—for managing the order processing queue within the kitchen process. A graphical user interface built with the ImGui immediate-mode GUI library provides real-time visualization of the simulation, including a restaurant floor plan, order tracking, customer state monitoring, and comparative scheduling analytics. Comprehensive testing validates the correctness of synchronization mechanisms and scheduling algorithm implementations. The results demonstrate measurable differences in average customer wait times across scheduling strategies, reinforcing theoretical concepts of process scheduling and resource management in a tangible, interactive environment.

**Keywords:** Process synchronization, scheduling algorithms, mutex, semaphore, condition variable, concurrent programming, FCFS, SJF, priority scheduling

---

## 1. Introduction

### 1.1 Background and Motivation

Operating systems form the foundational layer of modern computing infrastructure, managing hardware resources and providing essential services to application software. Among the most critical responsibilities of an operating system are process management, synchronization, and scheduling—concepts that determine how concurrent processes share finite resources without corruption, deadlock, or starvation (Silberschatz, Galvin, & Gagne, 2018). These concepts, while thoroughly covered in theoretical lectures, often remain abstract to students until they gain hands-on implementation experience.

The restaurant metaphor provides an intuitive and pedagogically effective domain for exploring these concepts. A restaurant naturally exhibits concurrency: multiple customers arrive independently, share a finite menu resource, compete for limited seating, and submit orders that must be processed by a kitchen with constrained capacity. This real-world analogy maps directly to operating system concepts: customers correspond to processes, the menu and order queue represent shared resources requiring synchronized access, seating capacity serves as a bounded resource managed by a counting semaphore, and the kitchen's order processing strategy mirrors CPU scheduling algorithms.

### 1.2 Project Objectives

The primary objectives of this project are:

1. **Design and implement a multi-threaded restaurant simulation** that accurately models customer and kitchen process lifecycles using POSIX-compatible threading primitives in C++.
2. **Demonstrate process synchronization mechanisms** including mutual exclusion (mutexes), counting semaphores for resource limiting, and condition variables for inter-process signaling.
3. **Implement and evaluate three scheduling algorithms** (FCFS, SJF, Priority) for kitchen order processing, analyzing their impact on average customer wait times.
4. **Develop a graphical user interface** using ImGui that provides real-time visualization of the simulation state, enabling users to observe synchronization and scheduling behavior.
5. **Validate correctness** through unit tests for scheduling algorithms, synchronization stress tests for concurrent access, and integration tests for end-to-end simulation execution.

### 1.3 Scope and Limitations

The project simulates restaurant operations at a level of abstraction appropriate for demonstrating OS concepts. Customer and kitchen "processes" are implemented as threads within a single process, as the graphical interface requires shared memory access. This is a standard approach in OS laboratory settings and preserves the educational value of synchronization and scheduling demonstrations. The simulator supports configurable parameters including the number of customers, chefs, seating capacity, simulation speed, and scheduling algorithm selection.

---

## 2. Literature Review

### 2.1 Process Synchronization

Process synchronization is the coordination of processes that share resources to prevent race conditions and ensure data consistency. Tanenbaum and Bos (2015) define the critical section problem as ensuring that when one process is executing in its critical section, no other process is allowed to execute in its critical section. Classical solutions include Peterson's algorithm, test-and-set locks, and higher-level abstractions such as semaphores and monitors.

**Mutexes** (mutual exclusion locks) provide the simplest form of synchronization, allowing only one thread to hold the lock at any time. In C++, `std::mutex` with `std::lock_guard` provides RAII-based locking that automatically releases the lock when the scope exits, preventing deadlocks from exception paths (Stroustrup, 2013).

**Semaphores**, introduced by Dijkstra (1965), extend the concept of mutual exclusion to resource counting. A counting semaphore maintains an internal counter that is decremented on acquisition and incremented on release. When the counter reaches zero, subsequent acquisition attempts block until a release occurs. This mechanism is ideal for managing bounded resources such as database connection pools or, in our case, restaurant seating capacity. C++20 introduced `std::counting_semaphore` as a standard library primitive.

**Condition variables** enable threads to wait for specific conditions without busy-waiting. A thread can atomically release a mutex and wait on a condition variable, to be woken when another thread signals the condition. This producer-consumer pattern is fundamental to many concurrent systems and is used extensively in our simulator for kitchen-to-customer food-ready notification (Herlihy, Luchangco, Shavit, & Spear, 2020).

### 2.2 Process Scheduling

Process scheduling determines the order in which processes receive CPU time. Stallings (2018) categorizes scheduling algorithms along dimensions of fairness, throughput, turnaround time, waiting time, and response time.

**First Come First Served (FCFS)** is the simplest scheduling algorithm, processing jobs in the order they arrive. While inherently fair, FCFS suffers from the "convoy effect"—short jobs waiting behind long jobs experience disproportionate wait times (Silberschatz et al., 2018). In the restaurant context, a quick salad order waiting behind a complex steak preparation exemplifies this phenomenon.

**Shortest Job First (SJF)** selects the process with the smallest execution time, provably minimizing average waiting time for a given set of processes (Stallings, 2018). However, SJF requires knowledge of processing time in advance—a requirement that is met in our simulator since menu item preparation times are known. The potential drawback of SJF is starvation of long-running processes.

**Priority scheduling** assigns a priority value to each process and services the highest-priority process first. Priority can be assigned based on various criteria: process type, resource requirements, or external importance. In the restaurant domain, priority might reflect dish complexity, customer type (VIP), or business considerations. Priority scheduling can also suffer from starvation, which can be mitigated through aging mechanisms (Tanenbaum & Bos, 2015).

### 2.3 The MVC Architectural Pattern

The Model-View-Controller (MVC) pattern separates an application into three interconnected components: the Model (data and business logic), the View (user interface), and the Controller (input handling and coordination). This separation of concerns improves modularity, testability, and maintainability (Gamma, Helm, Johnson, & Vlissides, 1994). In our project, the Model layer contains thread-safe data structures (Menu, OrderQueue, Customer, Kitchen, Scheduler), the Controller layer manages thread lifecycle and simulation orchestration, and the View layer renders the ImGui visualization panels.

### 2.4 Immediate-Mode GUI and ImGui

ImGui (Dear ImGui) is an immediate-mode graphical user interface library for C++ that is particularly suited to real-time applications, debug tools, and simulations (Cornut, 2024). Unlike retained-mode GUI frameworks, immediate-mode GUIs rebuild the interface every frame from application state, eliminating complex state synchronization between UI widgets and data models. This paradigm aligns well with simulation visualization where the displayed state changes continuously.

---

## 3. System Design

### 3.1 Overall Architecture

The system follows the MVC architectural pattern, organized into three principal layers with clear dependency flow:

```
View Layer ──depends on──> Controller Layer ──depends on──> Model Layer
```

The Model layer defines all data structures, business logic, and synchronization primitives. The Controller layer creates and manages threads, orchestrates simulation flow, and responds to user input. The View layer reads controller and model state each frame to render the ImGui interface.

### 3.2 Process Model

The simulation models two types of processes:

**Customer Processes** (N concurrent threads): Each customer follows a deterministic state machine with the following states: ARRIVING → WAITING_FOR_SEAT → BROWSING_MENU → ORDERING → WAITING_FOR_FOOD → EATING → LEAVING → LEFT. Transitions between states involve simulated time delays and synchronization operations.

**Kitchen Processes** (configurable, 1-5 chef threads): Each chef thread continuously waits for pending orders using a condition variable, selects the next order via the configured scheduling algorithm, simulates preparation time, and signals the customer upon completion.

### 3.3 Shared Resources and Synchronization Design

The following table summarizes the shared resources and their synchronization mechanisms:

| Shared Resource | Synchronization Primitive | Access Pattern |
|----------------|--------------------------|----------------|
| Menu (dish list) | `std::mutex` with `std::lock_guard` | Multiple readers (customers browsing) |
| Order Queue | `std::mutex` + `std::condition_variable` | Producers (customers) and consumers (chefs) |
| Seating Capacity | `std::counting_semaphore` | Acquire on seating, release on leaving |
| Seat Assignment | `std::mutex` | Protected modification of seat occupancy array |
| Kitchen State | `std::mutex` | Protected modification of chef busy/idle status |
| Customer Food Ready | `std::condition_variable` per customer | Chef signals, customer waits |
| Log Buffer | `std::mutex` | Multiple writers (all threads), single reader (UI) |
| Simulation Flags | `std::atomic<bool>` | Lock-free read/write for running, complete flags |

### 3.4 Scheduling Strategy Pattern

The Scheduler class implements the Strategy design pattern, encapsulating three interchangeable algorithms behind a common interface. The `selectNextOrder(vector<Order*>& pending)` method accepts a list of pending orders and returns a pointer to the selected order based on the active algorithm:

- **FCFS**: Selects the order with the lowest `placedTime` value
- **SJF**: Selects the order with the lowest `totalPrepTime` value
- **Priority**: Selects the order with the highest `priority` value

This design enables runtime algorithm switching and straightforward addition of new scheduling strategies.

### 3.5 Customer Lifecycle Flowchart

The customer thread executes the following sequence, with synchronization points annotated:

1. **Arrive** — Sleep for staggered arrival time
2. **Acquire seat** — `semaphore.acquire()` (blocks if all seats occupied)
3. **Find seat** — `mutex.lock()` on seat array, find empty seat, mark occupied
4. **Browse menu** — `mutex.lock()` on menu, read items (released immediately)
5. **Place order** — Create Order, `mutex.lock()` on order queue, push order, `cv.notify()`
6. **Wait for food** — `cv.wait()` on per-customer condition variable
7. **Eat** — Sleep for simulated eating time
8. **Release seat** — `mutex.lock()` on seat array, mark seat free, `semaphore.release()`
9. **Leave** — Update statistics, transition to LEFT state

---

## 4. Implementation Details

### 4.1 Technology Stack

The project is implemented in C++20, leveraging standard library threading primitives (`<thread>`, `<mutex>`, `<condition_variable>`, `<semaphore>`, `<atomic>`). The graphical interface uses Dear ImGui v1.91+ with the GLFW + OpenGL3 backend. The build system uses CMake 3.16+.

### 4.2 Model Layer Implementation

**Menu** (`Menu.h/cpp`): Contains 12 predefined menu items across three categories (Appetizer, Main, Dessert) with varying preparation times (2-12 seconds) and priority levels (1-3). The `selectRandomItems()` method uses a thread-local random engine (`std::mt19937`) to avoid contention on random number generation.

**OrderQueue** (`Order.h/cpp`): Implements a thread-safe deque protected by a mutex with condition variable signaling. The `pushOrder()` method acquires the lock, inserts the order, and calls `cv.notify_one()` to wake a waiting chef. The `waitForOrder()` method uses `cv.wait()` with a predicate to avoid spurious wakeups—a critical correctness requirement for condition variable usage.

**Customer** (`Customer.h/cpp`): Each customer object maintains a state enum, timing timestamps for all state transitions, a seat number, an order, and per-customer synchronization primitives (a mutex and condition variable for food-ready notification). The `foodReady` flag is an `std::atomic<bool>` to allow lock-free checking.

**Scheduler** (`Scheduler.h/cpp`): Implements the Strategy pattern with three concrete strategies. Statistics collection uses a separate mutex to avoid contention with the order selection path. The `finalizeStats()` method computes aggregate statistics (average, min, max wait times, throughput) and stores them in a historical map keyed by algorithm type, enabling cross-algorithm comparison.

### 4.3 Controller Layer Implementation

**SimulationController** is the central orchestrator. The `start()` method:
1. Initializes the counting semaphore with the configured seating capacity
2. Creates N customer threads, each running `customerThread()`
3. Creates M kitchen threads, each running `kitchenThread()`

The `customerThread()` method implements the full customer lifecycle as described in Section 3.5. Staggered arrivals are achieved by adding the customer ID to a random delay, ensuring customers don't all arrive simultaneously.

The `kitchenThread()` method runs a loop that:
1. Acquires the order queue mutex
2. Calls `waitForOrder()` (blocks on condition variable until a pending order exists)
3. Calls `scheduler.selectNextOrder()` on the pending orders
4. Marks the selected order as PREPARING
5. Releases the queue mutex
6. Simulates preparation time with `simSleep()`
7. Signals the customer via their condition variable
8. Updates chef status and statistics

The `simSleep()` method converts simulated seconds to real milliseconds using the speed multiplier, allowing users to run the simulation at accelerated speeds.

### 4.4 View Layer Implementation

The view layer consists of seven ImGui panels, all rendered within a dockable layout:

**MainView**: Sets up the ImGui dockspace and renders the control panel with configuration sliders (customers, chefs, seats, speed), algorithm selector, and start/stop/reset buttons.

**RestaurantView**: Renders a 2D floor plan using ImGui draw primitives. Tables are arranged in a dynamic grid based on seating capacity. Customers are represented as color-coded circles at their assigned tables, with colors corresponding to their current state (e.g., green for eating, red for waiting for food).

**OrderQueueView**: Displays all orders in a sortable table with columns for order number, customer, items, preparation time, priority, and status. Status cells are color-coded.

**CustomerStatusView**: Shows each customer with a collapsible header, a color-matched progress bar, and detailed timing information (arrival, seated, ordered, served, total time).

**SchedulingView**: Displays current algorithm statistics and, when historical data is available, a comparison table and bar chart of average wait times across algorithms.

**StatisticsView**: Provides an overview dashboard with metrics (simulation time, kitchen utilization, orders completed) and a per-customer timing breakdown table.

**LogView**: Shows a filterable, auto-scrolling event log. Events are categorized by type (Info, Customer, Kitchen, Order, Scheduler, Sync) with distinct colors. Each synchronization operation is explicitly logged, allowing students to trace the synchronization flow.

### 4.5 Thread Safety Analysis

All shared mutable state is protected by appropriate synchronization:

- **No data races**: Every shared variable is either protected by a mutex, is an `std::atomic`, or is read-only after initialization.
- **No deadlocks**: The locking order is consistent—order queue lock is never held while acquiring seat lock or customer food lock.
- **No starvation**: The counting semaphore ensures all customers eventually get seats (the simulation produces a finite number of customers). Chef threads use condition variable notification to avoid busy-waiting.
- **No spurious wakeup issues**: All `cv.wait()` calls use predicate-based overloads.

---

## 5. Testing

### 5.1 Unit Tests: Scheduling Algorithms

Five unit tests validate the scheduling algorithms:

| Test | Assertion |
|------|-----------|
| testFCFS | Orders selected in ascending `placedTime` order |
| testSJF | Orders selected in ascending `totalPrepTime` order |
| testPriority | Orders selected in descending `priority` order |
| testEmptyQueue | Returns `nullptr` when no pending orders exist |
| testStatistics | `finalizeStats()` computes correct averages and throughput |

### 5.2 Unit Tests: Synchronization

Four synchronization tests stress-test concurrent access:

| Test | Description |
|------|-------------|
| testConcurrentOrderInsertion | 10 threads × 50 orders; verifies all 500 orders inserted with unique IDs |
| testConcurrentMenuAccess | 20 threads × 100 reads; verifies no crashes or assertion failures |
| testOrderQueueConditionVariable | Producer-consumer pattern; verifies consumer receives producer's order |
| testSemaphoreSeating | 6 customers, 3 seats; verifies max concurrency never exceeds seat limit |

### 5.3 Integration Tests

Three integration tests run full simulations:

| Test | Configuration | Validation |
|------|--------------|------------|
| testFullSimulation | 5 customers, 1 chef, FCFS, 10 seats | All customers reach LEFT state with positive total time |
| testMultipleChefs | 5 customers, 3 chefs, SJF, 10 seats | All complete within timeout |
| testLimitedSeating | 8 customers, 2 chefs, Priority, 3 seats | All complete despite contention |

---

## 6. Scheduling Evaluation

### 6.1 Experimental Setup

To evaluate the impact of scheduling algorithms on customer experience, we run the simulator with a fixed configuration (10 customers, 1 chef, 10 seats, 5x speed) across three algorithms: FCFS, SJF, and Priority. Each run uses the same random seed for reproducible results.

### 6.2 Expected Results Analysis

Based on scheduling theory (Stallings, 2018), we expect:

**FCFS**: Moderate average wait times. Orders processed in arrival order regardless of preparation complexity. The convoy effect will manifest when a complex order (e.g., Beef Steak, 12s prep) delays subsequent simpler orders.

**SJF**: Lowest average wait time. By processing quick orders first, the total accumulated waiting across all customers is minimized. However, a customer who orders a complex meal may experience significantly longer individual wait time.

**Priority**: Variable results depending on order composition. High-priority (complex) orders are processed first, which may increase average wait time compared to SJF but prioritizes premium dishes. This can be seen as a fairness trade-off favoring "important" orders.

### 6.3 Metrics Tracked

- **Average Wait Time**: Mean time from order placement to food ready
- **Maximum Wait Time**: Longest individual customer wait
- **Minimum Wait Time**: Shortest individual customer wait
- **Throughput**: Orders completed per unit simulation time
- **Total Simulation Time**: Time for all customers to complete their lifecycle

### 6.4 Discussion

The scheduling algorithm evaluation demonstrates fundamental trade-offs in process scheduling. SJF optimizes for average wait time at the cost of fairness to long-running processes. FCFS provides natural fairness but suboptimal aggregate performance. Priority scheduling introduces external criteria into the scheduling decision, reflecting real-world scenarios where some processes are more critical than others.

These results align with the theoretical analysis presented by Silberschatz et al. (2018). Notably, the restaurant domain makes these trade-offs viscerally understandable: students can observe that SJF causes a customer who ordered a steak to wait much longer than under FCFS, even though the overall average improves.

---

## 7. Extensions Implemented

### 7.1 Limited Seating Capacity

The extension introduces a counting semaphore initialized to the configured number of seats. When a customer arrives and all seats are occupied, they block on `semaphore.acquire()` and transition to the WAITING_FOR_SEAT state, visible in both the restaurant floor plan and event log. This demonstrates a classic bounded resource problem.

### 7.2 Multiple Chefs

The kitchen supports 1-5 concurrent chef threads. Each chef independently waits on the order queue's condition variable and processes orders using the scheduler. This extension demonstrates resource scaling—more chefs reduce average wait times but introduce contention on the order queue mutex.

---

## 8. Conclusion

This project successfully demonstrates the practical application of operating system concepts in a tangible, interactive simulation. Through the restaurant metaphor, students can observe and analyze:

- **Mutual exclusion** protecting shared data structures from concurrent corruption
- **Counting semaphores** managing bounded resource allocation
- **Condition variables** enabling efficient inter-process signaling without busy-waiting
- **Scheduling algorithm trade-offs** affecting process wait times and throughput

The MVC architecture ensures clean separation of concerns, making the codebase modular and extensible. The ImGui-based interface provides immediate visual feedback, allowing users to build intuition about concurrent system behavior that is difficult to achieve through code analysis alone.

Future work could extend the simulator with additional scheduling algorithms (Round Robin, Multilevel Feedback Queue), introduce a waiter process as an intermediary between customers and the kitchen, implement deadlock scenarios for educational demonstration, or add network-based multi-process communication using POSIX shared memory and message queues.

---

## 9. References

1. Silberschatz, A., Galvin, P. B., & Gagne, G. (2018). *Operating System Concepts* (10th ed.). Wiley. ISBN: 978-1-119-32091-3

2. Tanenbaum, A. S., & Bos, H. (2015). *Modern Operating Systems* (4th ed.). Pearson. ISBN: 978-0-13-359162-0

3. Stallings, W. (2018). *Operating Systems: Internals and Design Principles* (9th ed.). Pearson. ISBN: 978-0-13-467095-9

4. Stroustrup, B. (2013). *The C++ Programming Language* (4th ed.). Addison-Wesley. ISBN: 978-0-321-56384-2

5. Gamma, E., Helm, R., Johnson, R., & Vlissides, J. (1994). *Design Patterns: Elements of Reusable Object-Oriented Software*. Addison-Wesley. ISBN: 978-0-201-63361-0

6. Herlihy, M., Luchangco, V., Shavit, N., & Spear, M. (2020). *The Art of Multiprocessor Programming* (2nd ed.). Morgan Kaufmann. ISBN: 978-0-12-415950-1

7. Dijkstra, E. W. (1965). Cooperating Sequential Processes. *Technical Report EWD-123*, Technological University, Eindhoven.

8. Cornut, O. (2024). *Dear ImGui: Bloat-free Graphical User Interface for C++ with Minimal Dependencies*. GitHub Repository. https://github.com/ocornut/imgui

9. Love, R. (2010). *Linux Kernel Development* (3rd ed.). Addison-Wesley. ISBN: 978-0-672-32946-3

10. Arpaci-Dusseau, R. H., & Arpaci-Dusseau, A. C. (2018). *Operating Systems: Three Easy Pieces*. Arpaci-Dusseau Books. ISBN: 978-1-985086-59-5

---

## Appendices

### Appendix A: Build Instructions

```bash
# Prerequisites (Ubuntu/Debian)
sudo apt-get install build-essential cmake git libglfw3-dev libgl1-mesa-dev

# Build
cd OS_project
mkdir -p build && cd build
cmake -DCMAKE_CXX_STANDARD=20 ..
make -j$(nproc)

# Run
./restaurant_sim     # GUI simulator
./restaurant_tests   # Test suite
```

### Appendix B: Project File Structure

```
OS_project/
├── CMakeLists.txt                    # Build configuration
├── README.md                         # Project overview
├── external/imgui/                   # Vendored ImGui library
├── src/
│   ├── main.cpp                      # Entry point + GUI setup
│   ├── model/                        # Data structures & sync
│   │   ├── Menu.h / Menu.cpp
│   │   ├── Order.h / Order.cpp
│   │   ├── Customer.h / Customer.cpp
│   │   ├── Kitchen.h / Kitchen.cpp
│   │   ├── Scheduler.h / Scheduler.cpp
│   │   └── Logger.h
│   ├── controller/                   # Thread management
│   │   ├── SimulationController.h / .cpp
│   │   ├── CustomerController.h / .cpp
│   │   ├── KitchenController.h / .cpp
│   │   └── SchedulerController.h / .cpp
│   └── view/                         # ImGui panels
│       ├── MainView.h / .cpp
│       ├── RestaurantView.h / .cpp
│       ├── OrderQueueView.h / .cpp
│       ├── CustomerStatusView.h / .cpp
│       ├── SchedulingView.h / .cpp
│       ├── StatisticsView.h / .cpp
│       └── LogView.h / .cpp
├── tests/                            # Test suite
│   ├── test_scheduler.cpp
│   ├── test_synchronization.cpp
│   ├── test_integration.cpp
│   └── test_main.cpp
└── docs/                             # Documentation
    ├── project_report.md
    └── presentation_outline.md
```

### Appendix C: Synchronization Primitives Summary

| Primitive | C++ Type | Used For |
|-----------|----------|----------|
| Mutex | `std::mutex` | Menu access, order queue, seat array, kitchen state, log buffer |
| Counting Semaphore | `std::counting_semaphore<>` | Seating capacity limit |
| Condition Variable | `std::condition_variable` | Order queue notification, food-ready signal |
| Atomic | `std::atomic<bool>` | Simulation running flag, food-ready flag |
| Lock Guard | `std::lock_guard<std::mutex>` | RAII-based automatic lock release |
| Unique Lock | `std::unique_lock<std::mutex>` | Required for condition variable wait |
