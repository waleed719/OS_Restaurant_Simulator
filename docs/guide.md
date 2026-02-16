# 🎓 VIVA Preparation Guide — Multi-Process Restaurant Simulator

This guide covers **everything** you need to know about your project to confidently answer any VIVA question. Read it top to bottom and you'll be ready.

---

## Table of Contents

1. [Project Overview (The Elevator Pitch)](#1-project-overview)
2. [Why a Restaurant? (The Analogy)](#2-why-a-restaurant)
3. [Architecture — MVC Pattern](#3-architecture)
4. [OS Concepts Used (This Is What They'll Ask Most)](#4-os-concepts)
5. [Scheduling Algorithms (Deep Dive)](#5-scheduling-algorithms)
6. [Code Walkthrough (File by File)](#6-code-walkthrough)
7. [How Threads Work in This Project](#7-how-threads-work)
8. [How to Demo the Project](#8-how-to-demo)
9. [Expected VIVA Questions & Answers](#9-viva-questions)
10. [Keywords & Definitions Cheat Sheet](#10-cheat-sheet)

---

## 1. Project Overview

**What is this project?**
A multi-process restaurant simulator built in C++ that uses real OS synchronization primitives (mutexes, semaphores, condition variables) and implements three scheduling algorithms (FCFS, SJF, Priority). It has a graphical interface using ImGui.

**In one sentence:**
> "I built a restaurant simulator where each customer and chef runs as a separate thread, sharing resources like menu, order queue, and seating — coordinated using mutexes, semaphores, and condition variables — with three interchangeable scheduling algorithms for order processing."

**Technologies:**
- **Language:** C++20
- **GUI:** Dear ImGui (GLFW + OpenGL3 backend)
- **Build System:** CMake
- **OS Primitives:** `std::mutex`, `std::counting_semaphore`, `std::condition_variable`, `std::atomic`

---

## 2. Why a Restaurant?

The restaurant is a **perfect analogy** for OS concepts. If asked "why did you choose this domain?", say:

| Restaurant Concept | OS Concept |
|---|---|
| Customers | Processes/Threads |
| Menu (shared, read by all) | Shared resource (read-only after init) |
| Order Queue (customers add, chefs take) | Producer-Consumer problem |
| Limited seats | Bounded resource (managed by counting semaphore) |
| Kitchen deciding which order to cook next | CPU Scheduling (FCFS, SJF, Priority) |
| Customer waiting for food | Process blocked on condition variable |
| Chef signaling "food ready" | `notify_one()` — inter-process communication |
| Multiple chefs cooking at once | Multi-processing / parallelism |

**Key phrase to say:** *"Every synchronization primitive I used maps directly to a real restaurant operation."*

---

## 3. Architecture

### MVC Pattern (Model-View-Controller)

```
┌──────────────┐     ┌──────────────────┐     ┌──────────────┐
│    MODEL     │ ◄── │   CONTROLLER     │ ◄── │     VIEW     │
│              │     │                  │     │              │
│ Menu         │     │ SimulationCtrl   │     │ MainView     │
│ Order/Queue  │     │ CustomerCtrl     │     │ RestaurantV  │
│ Customer     │     │ KitchenCtrl      │     │ OrderQueueV  │
│ Kitchen      │     │ SchedulerCtrl    │     │ CustomerV    │
│ Scheduler    │     │                  │     │ SchedulingV  │
│ Logger       │     │                  │     │ StatisticsV  │
│              │     │                  │     │ LogView      │
└──────────────┘     └──────────────────┘     └──────────────┘
  Data + Logic        Thread Management         GUI Rendering
  Sync Primitives     Simulation Flow            ImGui Panels
```

**Why MVC?**
- Model holds data and synchronization — can be tested independently
- Controller manages threads — separates concurrency logic from data
- View only reads state to render — no thread safety concerns in UI

**If asked:** *"MVC separates concerns. The model handles thread-safe data, the controller manages thread lifecycle, and the view just renders what it reads. This makes the code modular and testable."*

---

## 4. OS Concepts Used

### 4.1 Mutex (`std::mutex`)

**What it is:** A lock that ensures only one thread can access a shared resource at a time (mutual exclusion).

**Where we use it:**

| Resource | Why Mutex? |
|----------|-----------|
| Menu | Multiple customers read the menu; mutex prevents concurrent write issues |
| Order Queue | Customers add orders, chefs take orders — must not corrupt the queue |
| Seat Array | Multiple threads marking seats as occupied/free |
| Kitchen State | Chefs updating their busy/idle status |
| Log Buffer | All threads write log messages |

**How it works in code:**
```cpp
// RAII-style — lock_guard automatically releases on scope exit
{
    std::lock_guard<std::mutex> lock(m_seatMutex);
    m_seats[i] = true;  // Mark seat occupied
}  // ← Lock released automatically here
```

**Why `lock_guard`?** It uses RAII (Resource Acquisition Is Initialization) — the lock is released automatically even if an exception occurs. This prevents deadlocks.

**If asked "What happens without a mutex?":**
> "Without a mutex, two threads could read/write the same data simultaneously, causing a **race condition**. For example, two customers could be assigned the same seat, or an order could be partially written when a chef reads it — corrupting the data."

---

### 4.2 Counting Semaphore (`std::counting_semaphore`)

**What it is:** A synchronization primitive that maintains an internal counter. It allows up to N threads to access a resource simultaneously.

**Where we use it:** Seating capacity — only N customers can sit at a time.

**How it works:**
```cpp
// Initialize with number of seats (e.g., 5)
std::counting_semaphore<> seatSemaphore(5);

// Customer arrives — tries to get a seat
seatSemaphore.acquire();  // Counter: 5 → 4 (or blocks if 0)

// Customer leaves — releases the seat
seatSemaphore.release();  // Counter: 4 → 5
```

**Key points to remember:**
- `acquire()` decrements counter. If counter is 0, the thread **blocks** (waits).
- `release()` increments counter and wakes one waiting thread.
- A **binary semaphore** is a semaphore with max count = 1 (like a mutex).
- Our semaphore is **counting** because it allows multiple concurrent accesses (up to seat count).

**If asked "How is a semaphore different from a mutex?":**
> "A mutex is binary — only one thread holds it. A counting semaphore allows N threads to access a resource. In my project, I use a counting semaphore initialized to 5 seats, so 5 customers can sit simultaneously, but the 6th blocks until someone leaves."

---

### 4.3 Condition Variable (`std::condition_variable`)

**What it is:** A mechanism that lets a thread **wait** for a specific condition to become true, without busy-waiting (wasting CPU).

**Where we use it:**

1. **Kitchen waits for orders** — Chef thread sleeps until a customer pushes an order
2. **Customer waits for food** — Customer thread sleeps until the chef signals food is ready

**How it works — Kitchen waiting for orders:**
```cpp
// CHEF THREAD (Consumer):
std::unique_lock<std::mutex> lock(queue.getMutex());
queue.waitForOrder(lock);  // ← Sleeps here until order arrives
// Wakes up, processes order

// CUSTOMER THREAD (Producer):
queue.pushOrder(order);
// Inside pushOrder: cv.notify_one();  ← Wakes up one sleeping chef
```

**How it works — Customer waiting for food:**
```cpp
// CUSTOMER THREAD:
std::unique_lock<std::mutex> lock(customer->foodMutex);
customer->foodCv.wait(lock, [&]() {
    return customer->foodReady.load();  // Predicate to avoid spurious wakeups
});

// CHEF THREAD (when food is done):
customer->foodReady = true;
customer->foodCv.notify_one();  // ← Wakes up the waiting customer
```

**Critical concept — Spurious Wakeups:**
> "A condition variable can wake up a thread even when the condition hasn't changed. That's why we ALWAYS use a **predicate** (the lambda `[&]() { return ... }`) — so if the thread wakes up spuriously, it checks the condition and goes back to sleep if it's not actually true."

**If asked "What is a producer-consumer problem?":**
> "It's when one or more threads produce data (customers placing orders) and one or more threads consume it (chefs taking orders). The order queue is the shared buffer. The condition variable handles coordination — producers signal when they add, consumers wait when the queue is empty."

---

### 4.4 Atomic Variables (`std::atomic<bool>`)

**What it is:** A variable that can be read and written by multiple threads without a mutex, using hardware-level atomic instructions.

**Where we use it:**
- `m_running` — Simulation running flag (all threads check this)
- `m_simulationComplete` — Completion flag
- `customer->foodReady` — Food is served flag

**Why not a mutex?** For simple boolean flags that are read frequently and written rarely, atomics are more efficient than locking a mutex every time.

---

### 4.5 Deadlock Prevention

**If asked "How do you prevent deadlocks?":**

> "I prevent deadlocks by following these principles:"
> 1. **Consistent lock ordering** — I never hold the order queue lock while acquiring the seat lock or vice versa
> 2. **RAII locks** — `lock_guard` automatically releases locks, even on exceptions
> 3. **Condition variable predicates** — Prevent infinite waits from spurious wakeups
> 4. **Semaphore releases in stop()** — When the simulation stops, I release extra semaphore counts to unblock any waiting customers

---

## 5. Scheduling Algorithms

### 5.1 FCFS (First Come First Served)

**How it works:** Process the order that was placed first (smallest `placedTime`).

```cpp
// Selects the order with the earliest placement time
std::min_element(pending.begin(), pending.end(),
    [](Order* a, Order* b) { return a->placedTime < b->placedTime; });
```

**Pros:**
- Simple, fair — no starvation
- Easy to implement

**Cons:**
- **Convoy effect** — if a complex steak order (12s) comes first, all the quick salad orders (3s) wait behind it
- Higher average waiting time

**Real-world analogy:** Standing in line at a bank — first in, first served.

---

### 5.2 SJF (Shortest Job First)

**How it works:** Process the order with the shortest preparation time first.

```cpp
// Selects the order with the shortest preparation time
std::min_element(pending.begin(), pending.end(),
    [](Order* a, Order* b) { return a->totalPrepTime < b->totalPrepTime; });
```

**Pros:**
- **Optimal average waiting time** — mathematically proven to minimize it
- Quick orders served fast

**Cons:**
- **Starvation** — a complex order may never get processed if shorter ones keep arriving
- Requires knowing job length in advance (we know prep times from the menu)

**Real-world analogy:** "Express lane" at a grocery store — fewer items go first.

**If asked "How do you know the job length?":**
> "In my simulator, each menu item has a known preparation time. When a customer orders, the total prep time is the sum of their selected items' prep times. In real OS scheduling, SJF often uses past CPU burst history to estimate."

---

### 5.3 Priority Scheduling

**How it works:** Process the order with the highest priority value first.

```cpp
// Selects the order with the highest priority
std::max_element(pending.begin(), pending.end(),
    [](Order* a, Order* b) { return a->priority < b->priority; });
```

**Priority assignment:** Each menu item has a priority (1=low, 3=high). The order's priority is the maximum priority among its items.

**Pros:**
- Important/complex orders served first
- Flexible — priority can represent anything

**Cons:**
- **Starvation** — low-priority orders may wait indefinitely
- Can be mitigated with **aging** (increasing priority over time) — not implemented in our project

**If asked "What is aging?":**
> "Aging is a technique to prevent starvation in priority scheduling. You gradually increase the priority of waiting processes over time, so eventually even low-priority processes get served."

---

### 5.4 Comparison Table

| Metric | FCFS | SJF | Priority |
|--------|------|-----|----------|
| Average Wait Time | Medium | **Lowest** | Variable |
| Fairness | **Best** | Poor (starvation) | Poor (starvation) |
| Complexity | Simple | Needs job length | Needs priority assignment |
| Convoy Effect | **Yes** | No | No |
| Starvation | No | **Yes** | **Yes** |
| Optimal | No | **Yes** (for avg wait) | No |

---

## 6. Code Walkthrough

### Model Layer (Data + Synchronization)

| File | Purpose | Key Concepts |
|------|---------|-------------|
| `Menu.h/cpp` | 12 dishes with name, price, prep time, priority | Mutex-protected read access |
| `Order.h/cpp` | Order struct + thread-safe OrderQueue | Mutex + condition variable (producer-consumer) |
| `Customer.h/cpp` | Customer state machine (8 states) | Per-customer mutex + CV for food notification |
| `Kitchen.h/cpp` | Chef tracking (busy/idle, orders completed) | Mutex-protected chef status |
| `Scheduler.h/cpp` | FCFS, SJF, Priority implementations | Strategy design pattern |
| `Logger.h` | Thread-safe event logger | Mutex-protected log buffer |

### Controller Layer (Thread Management)

| File | Purpose |
|------|---------|
| `SimulationController.h/cpp` | **THE MAIN FILE** — creates customer/chef threads, manages semaphore, orchestrates entire simulation |
| `CustomerController.h/cpp` | Helper for formatting customer status strings |
| `KitchenController.h/cpp` | Helper for formatting chef status strings |
| `SchedulerController.h/cpp` | Maps algorithm names to enum values for UI |

### View Layer (GUI)

| File | What It Renders |
|------|----------------|
| `MainView.cpp` | Menu bar, control panel (config sliders, start/stop buttons) |
| `RestaurantView.cpp` | 2D floor plan with Kitchen, Dining, Waiting areas |
| `OrderQueueView.cpp` | Table of all orders with status colors |
| `CustomerStatusView.cpp` | Per-customer collapsible panels with progress bars |
| `SchedulingView.cpp` | Algorithm comparison table and bar chart |
| `StatisticsView.cpp` | Dashboard with timing breakdown |
| `LogView.cpp` | Filterable, color-coded event log |

---

## 7. How Threads Work in This Project

### Thread Creation

When you click "Start Simulation" with 5 customers and 2 chefs, the system creates **7 threads**:

```
Main Thread (UI rendering — ImGui loop)
├── Customer Thread 1  (customerThread function)
├── Customer Thread 2
├── Customer Thread 3
├── Customer Thread 4
├── Customer Thread 5
├── Chef Thread 1      (kitchenThread function)
└── Chef Thread 2
```

### Customer Thread Lifecycle

```
customerThread(customer) {
    1. ARRIVING        → sleep(staggered delay)
    2. WAITING_SEAT    → semaphore.acquire()     ← BLOCKS if no seats
    3. FIND SEAT       → mutex(seatArray)         ← Critical section
    4. BROWSING_MENU   → mutex(menu)              ← Read shared menu
    5. ORDERING        → mutex(orderQueue)        ← Push order + CV notify
    6. WAITING_FOOD    → condVar.wait()           ← BLOCKS until food ready
    7. EATING          → sleep(eat time)
    8. LEAVING         → mutex(seatArray) + semaphore.release()
    9. LEFT            → increment completed counter
}
```

### Chef Thread Lifecycle

```
kitchenThread(chefId) {
    while (running) {
        1. WAIT           → condVar.wait()        ← BLOCKS until order exists
        2. SELECT ORDER   → scheduler.selectNext() ← Uses FCFS/SJF/Priority
        3. PREPARE        → sleep(prep time)
        4. SIGNAL READY   → customer.foodCv.notify_one()  ← Wakes customer
        5. UPDATE STATS   → increment orders completed
    }
}
```

### Critical Sections

A **critical section** is a section of code that accesses a shared resource and must be executed by only one thread at a time.

In this project, the critical sections are:
1. Reading/writing the order queue
2. Finding and marking a seat as occupied
3. Updating chef busy/idle status
4. Writing to the log buffer

All protected by `std::lock_guard<std::mutex>`.

---

## 8. How to Demo the Project

### Step-by-step demo script:

1. **Build and run:**
   ```bash
   cd ~/Documents/OS_project/build
   cmake .. && make -j$(nproc)
   ./restaurant_sim
   ```

2. **Show FCFS first:**
   - Set: 5 customers, 1 chef, 5 seats, 2x speed, FCFS
   - Click Start → Point out the floor plan, customer states changing, orders being processed in arrival order
   - After completion, note the average wait time

3. **Reset and show SJF:**
   - Click Reset → Change to SJF → Start
   - Point out: "Notice the chef picks the shortest order first, not the first one placed"
   - After completion, compare: "Average wait time is lower with SJF"

4. **Show limited seating (semaphore demo):**
   - Reset → Set 8 customers, 3 seats, 2 chefs, Priority
   - Point out: "See the Waiting Area? Those 5 customers are blocked on the semaphore. As customers leave, the semaphore releases and new ones get seated."

5. **Show the log:**
   - Open the Log View → Filter to "Sync" events
   - Point out the explicit synchronization messages: "semaphore acquire", "mutex lock", "condition variable wait"

6. **Show scheduling comparison:**
   - After running all three algorithms, go to the Scheduling View
   - Show the comparison table and bar chart

---

## 9. Expected VIVA Questions & Answers

### Basic Questions

**Q: What is this project about?**
> "It's a restaurant simulator that demonstrates OS synchronization and scheduling concepts. Each customer and chef runs as a separate thread, sharing resources coordinated by mutexes, semaphores, and condition variables. It implements FCFS, SJF, and Priority scheduling."

**Q: What programming language and tools did you use?**
> "C++20 with the standard threading library. ImGui for the GUI with GLFW and OpenGL3 backend. CMake as the build system."

**Q: Why C++?**
> "C++ gives direct access to OS-level threading primitives through the standard library. `std::thread`, `std::mutex`, `std::semaphore`, and `std::condition_variable` map directly to POSIX pthread primitives. Also, ImGui is a C++ library."

---

### Synchronization Questions

**Q: What is a race condition? Does your project have any?**
> "A race condition occurs when two or more threads access shared data simultaneously and at least one modifies it. My project prevents race conditions by protecting all shared resources with mutexes. For example, the order queue uses a mutex so a customer adding an order and a chef taking an order can't corrupt the queue."

**Q: What is a critical section?**
> "A section of code that accesses a shared resource and must execute atomically — only one thread at a time. In my project, adding/removing orders from the queue, modifying the seat array, and updating chef status are all critical sections protected by mutexes."

**Q: What is mutual exclusion?**
> "The principle that at most one thread can be in a critical section at any time. I implement this using `std::mutex` with `lock_guard` for automatic lock management."

**Q: Explain the producer-consumer problem in your project.**
> "Customers are producers — they create orders and push them to the shared queue. Chefs are consumers — they take orders from the queue. The queue uses a mutex for thread-safe access and a condition variable for signaling. When a customer adds an order, it calls `notify_one()` to wake a sleeping chef. When the queue is empty, chefs call `wait()` to sleep instead of busy-waiting."

**Q: What is a deadlock? How do you prevent it?**
> "A deadlock is when two or more threads are waiting for each other to release resources, creating a circular dependency. I prevent it by: (1) consistent lock ordering — I never hold multiple locks in different orders, (2) RAII locks that auto-release, (3) releasing semaphore permits when stopping the simulation to unblock waiting threads."

**Q: What are the four conditions for deadlock?**
> "Coffman's conditions: (1) Mutual Exclusion, (2) Hold and Wait, (3) No Preemption, (4) Circular Wait. All four must exist simultaneously for a deadlock. I break the circular wait condition by never nesting locks in inconsistent order."

**Q: What is busy waiting? How do you avoid it?**
> "Busy waiting is when a thread continuously checks a condition in a loop, wasting CPU cycles. I avoid it using condition variables — threads sleep until notified, consuming zero CPU while waiting."

**Q: What is a semaphore? How is it different from a mutex?**
> "A semaphore is a counter-based synchronization primitive. A mutex is like a binary semaphore (count=1, only one thread). A counting semaphore allows up to N threads. I use a counting semaphore for seating — initialized to the number of seats, so exactly that many customers can sit simultaneously."

---

### Scheduling Questions

**Q: Explain FCFS. What is its disadvantage?**
> "FCFS processes jobs in arrival order. Its main disadvantage is the **convoy effect** — short jobs stuck behind long jobs. If a 12-second steak order arrives first, three 3-second salad orders all wait 12+ seconds."

**Q: Why is SJF optimal?**
> "SJF provably minimizes average waiting time. By processing short jobs first, you reduce the total accumulated waiting. Mathematically, for any set of jobs, no other non-preemptive algorithm can achieve a lower average wait time."

**Q: What is starvation? Which algorithms cause it?**
> "Starvation is when a process waits indefinitely because other processes keep getting priority. Both SJF and Priority scheduling can cause starvation — in SJF, long jobs; in Priority, low-priority jobs. FCFS does not cause starvation."

**Q: What design pattern did you use for scheduling?**
> "The Strategy pattern. The `Scheduler` class has a method `selectNextOrder()` that internally delegates to different strategies (FCFS, SJF, Priority) based on configuration. You can switch algorithms at runtime without modifying the kitchen code."

**Q: How would you add Round Robin scheduling?**
> "I would add a new case in the `selectNextOrder()` method. Round Robin would pick orders in rotation, giving each a fixed time quantum. If an order isn't finished in the quantum, it goes back to the queue. I'd need to add a `remainingTime` field to the Order struct."

---

### Architecture & Code Questions

**Q: What is MVC? Why did you use it?**
> "Model-View-Controller separates data (Model), presentation (View), and logic (Controller). I used it because: (1) the Model can be unit-tested without a GUI, (2) the View only reads data, avoiding thread safety issues in rendering, (3) the Controller manages threads separately from data structures."

**Q: Why threads instead of actual OS processes?**
> "ImGui requires rendering in a single process with shared memory. Using `fork()` would create separate address spaces, making shared data (order queue, customer states) much harder to access. Threads share the same address space, which is ideal for our synchronized simulation. The synchronization concepts (mutex, semaphore, CV) apply identically to both threads and processes."

**Q: How does the GUI update in real-time?**
> "ImGui is an immediate-mode GUI — it redraws every frame. The main loop runs ~60fps. Each frame, the view reads current state from the controller and model (which are being updated by background threads), and renders the latest information."

**Q: What is RAII?**
> "Resource Acquisition Is Initialization. It ties resource management to object lifetime. When I create a `lock_guard`, it acquires the mutex. When the `lock_guard` goes out of scope (even via exception), it automatically releases the mutex. This prevents resource leaks and forgotten unlocks."

---

### Advanced Questions

**Q: What happens when you click Stop mid-simulation?**
> "The `stop()` method: (1) sets `m_running = false` so all threads check and exit their loops, (2) signals all customer condition variables to wake them up, (3) releases extra semaphore permits to unblock any waiting customers, (4) joins all threads with `t.join()` to wait for clean shutdown."

**Q: How do you handle thread cleanup?**
> "`stop()` joins all customer and kitchen threads, ensuring they finish before the controller is destroyed. The destructor calls `stop()` automatically as a safety net."

**Q: What is `std::atomic` and when do you use it instead of a mutex?**
> "An atomic variable uses hardware-level instructions to ensure read/write operations are indivisible. I use atomics for simple boolean flags (`m_running`, `foodReady`) that are read frequently by many threads. For complex operations involving multiple variables, I use mutexes."

**Q: Can you explain thread starvation vs deadlock?**
> "Deadlock: threads are permanently blocked, waiting for each other — no progress at all. Starvation: a thread keeps getting delayed because others keep getting priority, but the system still makes progress overall. Starvation is about fairness; deadlock is about total system halt."

---

## 10. Keywords & Definitions Cheat Sheet

| Term | Definition |
|------|-----------|
| **Thread** | Lightweight unit of execution within a process; shares address space |
| **Process** | Independent program with its own memory space |
| **Mutex** | Mutual exclusion lock; one thread at a time |
| **Semaphore** | Counter-based sync; allows N concurrent accesses |
| **Condition Variable** | Allows threads to wait/signal for specific conditions |
| **Atomic** | Hardware-enforced indivisible read/write operation |
| **Critical Section** | Code accessing shared resources; needs protection |
| **Race Condition** | Bug from unsynchronized concurrent access |
| **Deadlock** | Circular wait; threads block forever |
| **Starvation** | A thread never gets served due to unfairness |
| **Busy Waiting** | Wasting CPU in a polling loop instead of sleeping |
| **RAII** | Resource management tied to object scope/lifetime |
| **Producer-Consumer** | Pattern where producers add to buffer, consumers take |
| **Convoy Effect** | Short jobs delayed behind long job (FCFS problem) |
| **Context Switch** | OS saving/restoring thread state when switching execution |
| **Throughput** | Number of processes completed per unit time |
| **Turnaround Time** | Total time from submission to completion |
| **Waiting Time** | Time spent waiting in the ready queue |
| **Aging** | Gradually increasing priority to prevent starvation |
| **Strategy Pattern** | Design pattern; interchangeable algorithms at runtime |
| **MVC** | Model-View-Controller architectural pattern |
| **FCFS** | First Come First Served scheduling |
| **SJF** | Shortest Job First scheduling |
| **Priority Scheduling** | Highest priority process served first |
| **Round Robin** | Time-quantum based fair scheduling (not implemented) |

---

## Final Tips for VIVA

1. **Start with the big picture** — "This is a restaurant simulator demonstrating synchronization and scheduling"
2. **Map everything to OS concepts** — don't just describe code, relate it to mutexes, semaphores, etc.
3. **Know the trade-offs** — FCFS vs SJF vs Priority, mutex vs semaphore vs atomic
4. **Be ready to demo** — show the floor plan, log events, scheduling comparison
5. **Know your code** — especially `SimulationController.cpp` — that's where all the threading happens
6. **If you don't know an answer**, relate it to something you do know in the project

**Good luck! 🚀**
