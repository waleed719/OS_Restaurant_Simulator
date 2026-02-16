#pragma once
#include "model/Menu.h"
#include <string>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <chrono>
#include <functional>

namespace restaurant {

/**
 * @brief Status of an order in its lifecycle.
 */
enum class OrderStatus {
    PENDING,      // Placed but not yet picked up by kitchen
    PREPARING,    // Currently being prepared
    READY,        // Preparation complete, waiting for customer
    COMPLETED     // Customer has received the food
};

inline const char* orderStatusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::PENDING:   return "Pending";
        case OrderStatus::PREPARING: return "Preparing";
        case OrderStatus::READY:     return "Ready";
        case OrderStatus::COMPLETED: return "Completed";
        default:                     return "Unknown";
    }
}

/**
 * @brief Represents a single customer order.
 */
struct Order {
    int                     orderId;
    int                     customerId;
    std::vector<MenuItem>   items;
    int                     totalPrepTime;    // Sum of item prep times
    int                     priority;         // Max priority from items
    OrderStatus             status;

    // Timing (simulation clock)
    double                  placedTime;
    double                  startPrepTime;
    double                  readyTime;
    double                  completedTime;

    // For customer notification
    std::mutex*                     readyMutex;
    std::condition_variable*        readyCv;
    bool                            isReady;

    Order();
    double getWaitTime() const;
    double getTurnaroundTime() const;
    std::string getItemNames() const;
};

/**
 * @brief Thread-safe order queue with condition variable signaling.
 *
 * This is the critical shared resource protected by mutex.
 * The kitchen waits on the condition variable for new orders.
 */
class OrderQueue {
public:
    OrderQueue();

    /// Add an order (called by customer threads).
    int pushOrder(Order order);

    /// Get all pending orders (for scheduler to pick from).
    std::vector<Order*> getPendingOrders();

    /// Remove a specific order from pending (scheduler picked it).
    Order removeOrder(int orderId);

    /// Get count of pending orders.
    int pendingCount() const;

    /// Get all orders (for display purposes).
    std::vector<Order> getAllOrders() const;

    /// Wait until there is at least one pending order.
    void waitForOrder(std::unique_lock<std::mutex>& lock);

    /// Signal that a new order is available.
    void notifyNewOrder();

    /// Get the internal mutex (for external locking).
    std::mutex& getMutex();

    /// Check if the queue should stop (simulation ended).
    bool shouldStop() const;
    void setStop(bool stop);

private:
    mutable std::mutex          m_mutex;
    std::condition_variable     m_cv;
    std::deque<Order>           m_orders;
    bool                        m_stop;
    int                         m_nextOrderId;
};

} // namespace restaurant
