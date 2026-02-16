#pragma once
#include "model/Order.h"
#include <vector>
#include <mutex>
#include <atomic>

namespace restaurant {

/**
 * @brief Represents a chef in the kitchen.
 */
struct Chef {
    int         id;
    bool        isBusy;
    int         currentOrderId;
    std::string currentOrderItems;
    double      startTime;
    int         ordersCompleted;

    Chef(int id) : id(id), isBusy(false), currentOrderId(-1),
                   startTime(0), ordersCompleted(0) {}
};

/**
 * @brief Kitchen model managing chefs and tracking kitchen metrics.
 *
 * Supports multiple chefs (extension feature). Each chef processes
 * one order at a time.
 */
class Kitchen {
public:
    Kitchen(int numChefs = 1);

    void setNumChefs(int n);
    int getNumChefs() const;

    std::vector<Chef>& getChefs() { return m_chefs; }
    const std::vector<Chef>& getChefs() const { return m_chefs; }

    // Statistics
    int getTotalOrdersCompleted() const { return m_totalCompleted; }
    void incrementCompleted() { ++m_totalCompleted; }

    double getUtilization() const;

    // Thread-safe access
    std::mutex& getMutex() { return m_mutex; }

    void reset();

private:
    mutable std::mutex      m_mutex;
    std::vector<Chef>       m_chefs;
    std::atomic<int>        m_totalCompleted;
};

} // namespace restaurant
