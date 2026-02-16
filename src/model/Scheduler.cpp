#include "model/Scheduler.h"
#include <algorithm>
#include <numeric>
#include <climits>

namespace restaurant {

Scheduler::Scheduler(SchedulingAlgorithm algo)
    : m_algorithm(algo)
{
    m_currentStats.algorithm = algo;
}

void Scheduler::setAlgorithm(SchedulingAlgorithm algo) {
    m_algorithm = algo;
    resetStats();
    m_currentStats.algorithm = algo;
}

Order* Scheduler::selectNextOrder(std::vector<Order*>& pendingOrders) {
    if (pendingOrders.empty()) return nullptr;

    switch (m_algorithm) {
        case SchedulingAlgorithm::FCFS:     return selectFCFS(pendingOrders);
        case SchedulingAlgorithm::SJF:      return selectSJF(pendingOrders);
        case SchedulingAlgorithm::PRIORITY: return selectPriority(pendingOrders);
        default:                            return selectFCFS(pendingOrders);
    }
}

/**
 * @brief FCFS: Select the order that was placed first (lowest placedTime).
 */
Order* Scheduler::selectFCFS(std::vector<Order*>& pending) {
    Order* earliest = pending[0];
    for (auto* o : pending) {
        if (o->placedTime < earliest->placedTime) {
            earliest = o;
        }
    }
    return earliest;
}

/**
 * @brief SJF: Select the order with the shortest total preparation time.
 */
Order* Scheduler::selectSJF(std::vector<Order*>& pending) {
    Order* shortest = pending[0];
    for (auto* o : pending) {
        if (o->totalPrepTime < shortest->totalPrepTime) {
            shortest = o;
        }
    }
    return shortest;
}

/**
 * @brief Priority: Select the order with the highest priority value.
 */
Order* Scheduler::selectPriority(std::vector<Order*>& pending) {
    Order* highest = pending[0];
    for (auto* o : pending) {
        if (o->priority > highest->priority) {
            highest = o;
        }
    }
    return highest;
}

void Scheduler::recordOrderCompletion(const Order& order) {
    std::lock_guard<std::mutex> lock(m_statsMutex);
    double waitTime = order.getWaitTime();
    m_currentStats.waitTimes.push_back(waitTime);
    m_currentStats.totalOrders++;
}

SchedulingStats Scheduler::getStats() const {
    std::lock_guard<std::mutex> lock(m_statsMutex);
    return m_currentStats;
}

void Scheduler::resetStats() {
    std::lock_guard<std::mutex> lock(m_statsMutex);
    m_currentStats = SchedulingStats();
}

void Scheduler::finalizeStats(double totalSimTime) {
    std::lock_guard<std::mutex> lock(m_statsMutex);

    m_currentStats.totalSimTime = totalSimTime;

    if (!m_currentStats.waitTimes.empty()) {
        double sum = std::accumulate(
            m_currentStats.waitTimes.begin(),
            m_currentStats.waitTimes.end(), 0.0);
        m_currentStats.avgWaitTime = sum / m_currentStats.waitTimes.size();

        m_currentStats.maxWaitTime = *std::max_element(
            m_currentStats.waitTimes.begin(), m_currentStats.waitTimes.end());
        m_currentStats.minWaitTime = *std::min_element(
            m_currentStats.waitTimes.begin(), m_currentStats.waitTimes.end());
    }

    if (totalSimTime > 0) {
        m_currentStats.throughput = m_currentStats.totalOrders / totalSimTime;
    }

    // Store in historical data
    m_historicalStats[m_currentStats.algorithm] = m_currentStats;
}

} // namespace restaurant
