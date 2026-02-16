# Presentation Outline — Multi-Process Restaurant Simulator

## Slide 1: Title
- **Multi-Process Restaurant Simulator**
- OS Lab Project
- Course: Operating Systems
- Student Name, Date

---

## Slide 2: Problem Statement
- OS concepts (synchronization, scheduling) are abstract
- Need hands-on experience with concurrent systems
- Goal: Build an interactive simulator that demonstrates these concepts

---

## Slide 3: Project Overview
- C++20 multi-threaded restaurant simulation
- ImGui graphical interface (real-time visualization)
- MVC architecture for clean separation
- Covers: mutex, semaphore, condition variables, FCFS/SJF/Priority scheduling

---

## Slide 4: Architecture Diagram
- **Diagram**: Three-layer MVC with arrows showing data flow
  - Model → Data structures, synchronization primitives
  - Controller → Thread management, simulation orchestration
  - View → 7 ImGui panels (floor plan, orders, stats, log)

---

## Slide 5: Process Model
- **Customer Process** (N threads):
  - State machine: Arrive → Seat → Browse → Order → Wait → Eat → Leave
- **Kitchen Process** (M threads):
  - Wait for orders → Pick (scheduler) → Prepare → Signal customer
- Diagram showing thread interactions

---

## Slide 6: Synchronization Mechanisms
- **Mutex**: Protects shared menu, order queue, seat array
- **Counting Semaphore**: Limits seating capacity (acquire/release)
- **Condition Variable**: Kitchen waits for orders; customer waits for food
- **Atomic**: Lock-free simulation control flags
- Table mapping primitives to resources

---

## Slide 7: Scheduling Algorithms
- **FCFS**: First arrival processed first (fair, convoy effect)
- **SJF**: Shortest prep time first (optimal avg wait, possible starvation)
- **Priority**: Highest priority first (complex dish preference)
- Strategy pattern allows runtime switching

---

## Slide 8: GUI Demonstration (Live Demo / Screenshots)
- Control panel with configuration
- Restaurant floor plan with color-coded customers
- Order queue table
- Customer status with progress bars
- Event log with synchronization events
- Scheduling analysis panel

---

## Slide 9: Testing Results
- **Scheduler tests**: FCFS, SJF, Priority selection correctness ✓
- **Synchronization tests**: 10 threads × 50 concurrent insertions, no data corruption ✓
- **Semaphore test**: Max concurrency never exceeds seat limit ✓
- **Integration tests**: Full simulations complete with all configurations ✓

---

## Slide 10: Scheduling Evaluation
- Comparison table: FCFS vs SJF vs Priority
  - Average wait time
  - Max/Min wait time
  - Throughput
- Bar chart visualization
- Discussion: SJF minimizes average, FCFS is fairest, Priority serves complex orders first

---

## Slide 11: Extensions
- **Limited Seating**: Semaphore-controlled bounded resource
- **Multiple Chefs**: Scalable kitchen with 1-5 concurrent threads
- Both visible in GUI (waiting area, chef status indicators)

---

## Slide 12: Key Takeaways
- Synchronization primitives prevent data corruption in concurrent systems
- Different scheduling algorithms create measurable trade-offs
- Hands-on simulation makes abstract OS concepts tangible
- MVC pattern ensures maintainable, testable code

---

## Slide 13: Future Work
- Round Robin and Multilevel Feedback Queue scheduling
- Waiter process as IPC intermediary
- Deadlock scenario demonstration
- POSIX shared memory for true multi-process (fork-based) implementation

---

## Slide 14: Q&A
- Questions & Discussion
- Live demo available
