#include "controller/SimulationController.h"
#include <random>
#include <algorithm>
#include <numeric>
#include <sstream>

namespace restaurant {

SimulationController::SimulationController()
    : m_running(false), m_simulationComplete(false), m_completedCustomers(0)
{}

SimulationController::~SimulationController() {
    stop();
}

void SimulationController::start(const SimulationConfig& config) {
    if (m_running) return;

    reset();
    m_config = config;
    m_running = true;
    m_simulationComplete = false;
    m_completedCustomers = 0;

    // Initialize kitchen
    m_kitchen.setNumChefs(config.numChefs);

    // Initialize scheduler
    m_scheduler.setAlgorithm(config.algorithm);

    // Initialize seating
    m_seats.assign(config.seatingCapacity, false);
    m_seatSemaphore = std::make_unique<std::counting_semaphore<>>(config.seatingCapacity);

    // Clear order queue
    m_orderQueue.setStop(false);

    // Clear logger
    Logger::instance().clear();

    m_startTime = std::chrono::steady_clock::now();

    Logger::instance().log(LogType::INFO, 0,
        "Simulation started: " + std::to_string(config.numCustomers) +
        " customers, " + std::to_string(config.numChefs) +
        " chefs, " + std::to_string(config.seatingCapacity) +
        " seats, Algorithm: " +
        schedulingAlgorithmToString(config.algorithm));

    // Create customer processes (threads)
    m_customers.clear();
    for (int i = 0; i < config.numCustomers; ++i) {
        auto customer = std::make_shared<Customer>(i + 1);
        m_customers.push_back(customer);
    }

    // Start kitchen threads (chef processes)
    for (int i = 0; i < config.numChefs; ++i) {
        m_kitchenThreads.emplace_back(&SimulationController::kitchenThread, this, i);
    }

    // Start customer threads with staggered arrivals
    for (int i = 0; i < config.numCustomers; ++i) {
        m_customerThreads.emplace_back(
            &SimulationController::customerThread, this, m_customers[i]);
    }
}

void SimulationController::stop() {
    if (!m_stopped) {
        m_stopTime = std::chrono::steady_clock::now();
        m_stopped = true;
    }
    m_running = false;
    m_orderQueue.setStop(true);

    // Wake up any waiting customers
    for (auto& c : m_customers) {
        if (c) {
            c->foodReady = true;
            c->foodCv.notify_all();
        }
    }

    // Release semaphore to unblock waiting customers
    if (m_seatSemaphore) {
        for (int i = 0; i < m_config.numCustomers; ++i) {
            m_seatSemaphore->release();
        }
    }

    for (auto& t : m_customerThreads) {
        if (t.joinable()) t.join();
    }
    for (auto& t : m_kitchenThreads) {
        if (t.joinable()) t.join();
    }
    m_customerThreads.clear();
    m_kitchenThreads.clear();
}

void SimulationController::reset() {
    stop();
    m_customers.clear();
    m_kitchen.reset();
    m_scheduler.resetStats();
    m_completedCustomers = 0;
    m_simulationComplete = false;
    m_stopped = false;
    Logger::instance().clear();
}

double SimulationController::getSimulationTime() const {
    if (!m_running && !m_simulationComplete && !m_stopped) return 0;
    auto endPoint = m_stopped ? m_stopTime : std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(endPoint - m_startTime).count();
    return elapsed * m_config.speedMultiplier;
}

double SimulationController::getElapsedWallTime() const {
    if (!m_running && !m_simulationComplete && !m_stopped) return 0;
    auto endPoint = m_stopped ? m_stopTime : std::chrono::steady_clock::now();
    return std::chrono::duration<double>(endPoint - m_startTime).count();
}

int SimulationController::getCompletedCustomers() const {
    return m_completedCustomers;
}

double SimulationController::getAverageWaitTime() const {
    auto stats = m_scheduler.getStats();
    return stats.avgWaitTime;
}

double SimulationController::getAverageTotalTime() const {
    double total = 0;
    int count = 0;
    for (const auto& c : m_customers) {
        double t = c->getTotalTime();
        if (t > 0) {
            total += t;
            ++count;
        }
    }
    return count > 0 ? total / count : 0;
}

void SimulationController::simSleep(int simulatedSeconds) {
    // Convert simulated time to real time using speed multiplier
    int realMs = static_cast<int>(
        (simulatedSeconds * 1000.0) / m_config.speedMultiplier);
    std::this_thread::sleep_for(std::chrono::milliseconds(realMs));
}

// ─── Customer Thread ─────────────────────────────────────────────────

void SimulationController::customerThread(std::shared_ptr<Customer> customer) {
    static thread_local std::mt19937 rng(std::random_device{}());

    int id = customer->getId();

    // 1. ARRIVING — staggered arrival
    customer->setState(CustomerState::ARRIVING);
    std::uniform_int_distribution<int> arrivalDist(0, 3);
    int arrivalDelay = arrivalDist(rng) + (id - 1);   // Stagger arrivals
    simSleep(arrivalDelay);

    if (!m_running) return;

    customer->setArrivalTime(getSimulationTime());
    Logger::instance().log(LogType::CUSTOMER, getSimulationTime(),
        "Customer " + std::to_string(id) + " arrived at the restaurant");

    // 2. WAITING FOR SEAT — acquire semaphore
    customer->setState(CustomerState::WAITING_FOR_SEAT);
    Logger::instance().log(LogType::SYNC, getSimulationTime(),
        "Customer " + std::to_string(id) + " waiting for a seat (semaphore acquire)");

    m_seatSemaphore->acquire();  // Block until seat available

    if (!m_running) return;

    // Find and occupy a seat
    {
        std::lock_guard<std::mutex> lock(m_seatMutex);
        for (int i = 0; i < static_cast<int>(m_seats.size()); ++i) {
            if (!m_seats[i]) {
                m_seats[i] = true;
                customer->setSeatNumber(i + 1);
                break;
            }
        }
    }

    customer->setSeatedTime(getSimulationTime());
    Logger::instance().log(LogType::CUSTOMER, getSimulationTime(),
        "Customer " + std::to_string(id) + " seated at table " +
        std::to_string(customer->getSeatNumber()));

    // 3. BROWSING MENU — read shared menu resource
    customer->setState(CustomerState::BROWSING_MENU);
    Logger::instance().log(LogType::SYNC, getSimulationTime(),
        "Customer " + std::to_string(id) + " reading menu (shared resource, mutex-protected)");

    simSleep(2 + arrivalDist(rng));  // 2-5 seconds browsing

    if (!m_running) return;

    // 4. ORDERING — select items and place order
    customer->setState(CustomerState::ORDERING);
    auto selectedItems = m_menu.selectRandomItems();

    Order order;
    order.customerId = id;
    order.items = selectedItems;
    order.totalPrepTime = 0;
    order.priority = 0;
    for (const auto& item : selectedItems) {
        order.totalPrepTime += item.prepTimeSeconds;
        order.priority = std::max(order.priority, item.priority);
    }
    order.placedTime = getSimulationTime();
    order.status = OrderStatus::PENDING;
    order.readyMutex = &customer->foodMutex;
    order.readyCv = &customer->foodCv;
    order.isReady = false;

    customer->setOrder(order);

    std::ostringstream oss;
    oss << "Customer " << id << " ordered: " << order.getItemNames()
        << " (prep_time=" << order.totalPrepTime
        << "s, priority=" << order.priority << ")";
    Logger::instance().log(LogType::ORDER, getSimulationTime(), oss.str());

    // Push to shared order queue (mutex-protected)
    int assignedId = m_orderQueue.pushOrder(order);
    // Sync the assigned orderId back to the customer's copy
    customer->getOrder().orderId = assignedId;
    customer->setOrderedTime(getSimulationTime());

    // 5. WAITING FOR FOOD — wait on condition variable
    customer->setState(CustomerState::WAITING_FOR_FOOD);
    Logger::instance().log(LogType::SYNC, getSimulationTime(),
        "Customer " + std::to_string(id) +
        " waiting for food (condition variable wait)");

    {
        std::unique_lock<std::mutex> lock(customer->foodMutex);
        customer->foodCv.wait(lock, [&]() {
            return customer->foodReady.load() || !m_running;
        });
    }

    if (!m_running) return;

    customer->setServedTime(getSimulationTime());
    Logger::instance().log(LogType::CUSTOMER, getSimulationTime(),
        "Customer " + std::to_string(id) + " received their food!");

    // 6. EATING
    customer->setState(CustomerState::EATING);
    std::uniform_int_distribution<int> eatDist(3, 8);
    simSleep(eatDist(rng));

    if (!m_running) return;

    // 7. LEAVING — release seat (semaphore release)
    customer->setState(CustomerState::LEAVING);

    // Release the seat
    {
        std::lock_guard<std::mutex> lock(m_seatMutex);
        int seat = customer->getSeatNumber();
        if (seat > 0 && seat <= static_cast<int>(m_seats.size())) {
            m_seats[seat - 1] = false;
        }
    }
    m_seatSemaphore->release();  // Release semaphore

    Logger::instance().log(LogType::SYNC, getSimulationTime(),
        "Customer " + std::to_string(id) +
        " released seat (semaphore release)");

    customer->setLeftTime(getSimulationTime());

    Logger::instance().log(LogType::CUSTOMER, getSimulationTime(),
        "Customer " + std::to_string(id) + " left the restaurant. Total time: " +
        std::to_string(static_cast<int>(customer->getTotalTime())) + "s");

    customer->setState(CustomerState::LEFT);

    // Track completion
    m_completedCustomers++;

    // Check if all customers are done
    if (m_completedCustomers >= m_config.numCustomers) {
        Logger::instance().log(LogType::INFO, getSimulationTime(),
            "All customers have been served! Simulation complete.");
        m_scheduler.finalizeStats(getSimulationTime());
        m_simulationComplete = true;
        m_orderQueue.setStop(true);
    }
}

// ─── Kitchen Thread (per chef) ───────────────────────────────────────

void SimulationController::kitchenThread(int chefId) {
    Logger::instance().log(LogType::KITCHEN, getSimulationTime(),
        "Chef " + std::to_string(chefId + 1) + " is ready");

    while (m_running) {
        Order orderToProcess;
        bool hasOrder = false;

        {
            std::unique_lock<std::mutex> lock(m_orderQueue.getMutex());

            // Wait for orders
            m_orderQueue.waitForOrder(lock);

            if (m_orderQueue.shouldStop() || !m_running) break;

            // Use scheduler to select next order
            auto pending = m_orderQueue.getPendingOrders();
            if (pending.empty()) continue;

            Order* selected = m_scheduler.selectNextOrder(pending);
            if (!selected) continue;

            // Mark as preparing
            selected->status = OrderStatus::PREPARING;
            selected->startPrepTime = getSimulationTime();
            orderToProcess = *selected;
            hasOrder = true;

            // Sync PREPARING status to the customer's local order copy
            for (auto& c : m_customers) {
                if (c->getId() == selected->customerId) {
                    c->getOrder().status = OrderStatus::PREPARING;
                    c->getOrder().startPrepTime = selected->startPrepTime;
                    break;
                }
            }

            Logger::instance().log(LogType::SCHEDULER, getSimulationTime(),
                "Scheduler (" +
                std::string(schedulingAlgorithmToString(m_scheduler.getAlgorithm())) +
                ") selected Order #" + std::to_string(selected->orderId) +
                " for Customer " + std::to_string(selected->customerId));
        }

        if (!hasOrder) continue;

        // Update chef status
        {
            std::lock_guard<std::mutex> lock(m_kitchen.getMutex());
            auto& chefs = m_kitchen.getChefs();
            if (chefId < static_cast<int>(chefs.size())) {
                chefs[chefId].isBusy = true;
                chefs[chefId].currentOrderId = orderToProcess.orderId;
                chefs[chefId].currentOrderItems = orderToProcess.getItemNames();
                chefs[chefId].startTime = getSimulationTime();
            }
        }

        Logger::instance().log(LogType::KITCHEN, getSimulationTime(),
            "Chef " + std::to_string(chefId + 1) + " preparing Order #" +
            std::to_string(orderToProcess.orderId) + " (" +
            orderToProcess.getItemNames() + ") - ETA: " +
            std::to_string(orderToProcess.totalPrepTime) + "s");

        // Simulate preparation time
        simSleep(orderToProcess.totalPrepTime);

        if (!m_running) break;

        double readyTime = getSimulationTime();

        // Mark order as ready in the queue
        {
            std::lock_guard<std::mutex> lock(m_orderQueue.getMutex());
            // Update order status if it is still in the queue
            // (find it and update)
            auto allOrders = m_orderQueue.getPendingOrders();
            // The order was already set to PREPARING, find it by ID
        }

        // Signal the customer that food is ready
        for (auto& customer : m_customers) {
            if (customer->getId() == orderToProcess.customerId) {
                customer->foodReady = true;
                customer->foodCv.notify_one();

                // Update order timing
                Order& custOrder = customer->getOrder();
                custOrder.readyTime = readyTime;
                custOrder.completedTime = readyTime;
                custOrder.status = OrderStatus::READY;

                // Record stats
                m_scheduler.recordOrderCompletion(custOrder);

                Logger::instance().log(LogType::KITCHEN, getSimulationTime(),
                    "Chef " + std::to_string(chefId + 1) +
                    " completed Order #" + std::to_string(orderToProcess.orderId) +
                    " for Customer " + std::to_string(customer->getId()));
                break;
            }
        }

        // Update chef status
        {
            std::lock_guard<std::mutex> lock(m_kitchen.getMutex());
            auto& chefs = m_kitchen.getChefs();
            if (chefId < static_cast<int>(chefs.size())) {
                chefs[chefId].isBusy = false;
                chefs[chefId].currentOrderId = -1;
                chefs[chefId].currentOrderItems.clear();
                chefs[chefId].ordersCompleted++;
            }
        }

        m_kitchen.incrementCompleted();
    }

    Logger::instance().log(LogType::KITCHEN, getSimulationTime(),
        "Chef " + std::to_string(chefId + 1) + " finished shift");
}

} // namespace restaurant
