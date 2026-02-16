#pragma once
#include "model/Order.h"
#include <vector>
#include <string>
#include <mutex>
#include <map>

namespace restaurant {

/**
 * @brief Available scheduling algorithms for order processing.
 */
enum class SchedulingAlgorithm {
    FCFS,       // First Come First Served
    SJF,        // Shortest Job First (shortest prep time)
    PRIORITY    // Priority-based (highest priority first)
};

inline const char* schedulingAlgorithmToString(SchedulingAlgorithm a) {
    switch (a) {
        case SchedulingAlgorithm::FCFS:     return "FCFS (First Come First Served)";
        case SchedulingAlgorithm::SJF:      return "SJF (Shortest Job First)";
        case SchedulingAlgorithm::PRIORITY: return "Priority-Based";
        default:                             return "Unknown";
    }
}

/**
 * @brief Statistics collected for each scheduling algorithm run.
 */
struct SchedulingStats {
    SchedulingAlgorithm algorithm;
    int                 totalOrders;
    double              avgWaitTime;        // Average time from placement to prep start
    double              avgTurnaroundTime;  // Average time from placement to completion
    double              maxWaitTime;
    double              minWaitTime;
    double              throughput;         // Orders per second
    double              totalSimTime;
    std::vector<double> waitTimes;          // Individual wait times for distribution

    SchedulingStats()
        : algorithm(SchedulingAlgorithm::FCFS), totalOrders(0),
          avgWaitTime(0), avgTurnaroundTime(0), maxWaitTime(0),
          minWaitTime(0), throughput(0), totalSimTime(0) {}
};

/**
 * @brief Scheduler implementing multiple scheduling algorithms.
 *
 * Uses the strategy pattern to select the next order from the
 * pending orders based on the configured algorithm.
 */
class Scheduler {
public:
    Scheduler(SchedulingAlgorithm algo = SchedulingAlgorithm::FCFS);

    /// Set the scheduling algorithm.
    void setAlgorithm(SchedulingAlgorithm algo);
    SchedulingAlgorithm getAlgorithm() const { return m_algorithm; }

    /**
     * @brief Select the next order from the pending list.
     * @param pendingOrders Pointers to orders with PENDING status.
     * @return Pointer to the selected order, or nullptr if none.
     */
    Order* selectNextOrder(std::vector<Order*>& pendingOrders);

    // ─── Statistics ──────────────────────────────────────────────
    void recordOrderCompletion(const Order& order);
    SchedulingStats getStats() const;
    void resetStats();

    /// Store stats for a completed evaluation run.
    void finalizeStats(double totalSimTime);

    /// Get historical stats for comparison.
    std::map<SchedulingAlgorithm, SchedulingStats>& getHistoricalStats() {
        return m_historicalStats;
    }

private:
    Order* selectFCFS(std::vector<Order*>& pending);
    Order* selectSJF(std::vector<Order*>& pending);
    Order* selectPriority(std::vector<Order*>& pending);

    SchedulingAlgorithm     m_algorithm;
    mutable std::mutex      m_statsMutex;
    SchedulingStats         m_currentStats;
    std::map<SchedulingAlgorithm, SchedulingStats> m_historicalStats;
};

} // namespace restaurant
