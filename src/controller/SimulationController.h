#pragma once
#include "model/Menu.h"
#include "model/Order.h"
#include "model/Customer.h"
#include "model/Kitchen.h"
#include "model/Scheduler.h"
#include "model/Logger.h"
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>
#include <semaphore>
#include <functional>
#include <chrono>

namespace restaurant {

/**
 * @brief Configuration for a simulation run.
 */
struct SimulationConfig {
    int     numCustomers    = 5;
    int     numChefs        = 1;
    int     seatingCapacity = 10;
    float   speedMultiplier = 2.0f;   // Faster sim for demo
    SchedulingAlgorithm algorithm = SchedulingAlgorithm::FCFS;
};

/**
 * @brief Master controller that orchestrates the entire simulation.
 *
 * Creates customer and kitchen threads, manages synchronization,
 * and collects statistics. Follows the MVC pattern as the primary
 * controller connecting models to views.
 */
class SimulationController {
public:
    SimulationController();
    ~SimulationController();

    // Simulation lifecycle
    void start(const SimulationConfig& config);
    void stop();
    void reset();

    bool isRunning() const { return m_running; }

    // ─── Accessors for Views ─────────────────────────────────────
    const SimulationConfig& getConfig() const { return m_config; }
    Menu& getMenu() { return m_menu; }
    OrderQueue& getOrderQueue() { return m_orderQueue; }
    Kitchen& getKitchen() { return m_kitchen; }
    Scheduler& getScheduler() { return m_scheduler; }

    std::vector<std::shared_ptr<Customer>>& getCustomers() { return m_customers; }
    const std::vector<std::shared_ptr<Customer>>& getCustomers() const { return m_customers; }

    double getSimulationTime() const;
    double getElapsedWallTime() const;

    // ─── Statistics ──────────────────────────────────────────────
    int getCompletedCustomers() const;
    double getAverageWaitTime() const;
    double getAverageTotalTime() const;
    bool isSimulationComplete() const { return m_simulationComplete; }

private:
    void customerThread(std::shared_ptr<Customer> customer);
    void kitchenThread(int chefId);
    void simSleep(int simulatedSeconds);

    SimulationConfig                        m_config;
    Menu                                    m_menu;
    OrderQueue                              m_orderQueue;
    Kitchen                                 m_kitchen;
    Scheduler                               m_scheduler;

    std::vector<std::shared_ptr<Customer>>  m_customers;
    std::vector<std::thread>                m_customerThreads;
    std::vector<std::thread>                m_kitchenThreads;

    std::atomic<bool>                       m_running;
    std::atomic<bool>                       m_simulationComplete;
    std::atomic<bool>                       m_stopped{false};
    std::chrono::steady_clock::time_point   m_startTime;
    std::chrono::steady_clock::time_point   m_stopTime;

    // Seating semaphore (counting semaphore for limited seats)
    std::unique_ptr<std::counting_semaphore<>> m_seatSemaphore;

    // Track seats
    std::mutex                              m_seatMutex;
    std::vector<bool>                       m_seats;    // true = occupied
    int                                     m_completedCustomers;
};

} // namespace restaurant
