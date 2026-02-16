#include "model/Order.h"
#include <algorithm>
#include <sstream>

namespace restaurant {

// ─── Order ───────────────────────────────────────────────────────────

Order::Order()
    : orderId(0), customerId(0), totalPrepTime(0), priority(0),
      status(OrderStatus::PENDING),
      placedTime(0), startPrepTime(0), readyTime(0), completedTime(0),
      readyMutex(nullptr), readyCv(nullptr), isReady(false)
{}

double Order::getWaitTime() const {
    if (readyTime > 0 && placedTime > 0)
        return readyTime - placedTime;
    return 0;
}

double Order::getTurnaroundTime() const {
    if (completedTime > 0 && placedTime > 0)
        return completedTime - placedTime;
    return 0;
}

std::string Order::getItemNames() const {
    std::ostringstream oss;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << items[i].name;
    }
    return oss.str();
}

// ─── OrderQueue ──────────────────────────────────────────────────────

OrderQueue::OrderQueue()
    : m_stop(false), m_nextOrderId(1)
{}

int OrderQueue::pushOrder(Order order) {
    int assignedId;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        assignedId = m_nextOrderId++;
        order.orderId = assignedId;
        m_orders.push_back(std::move(order));
    }
    m_cv.notify_one();
    return assignedId;
}
std::vector<Order*> OrderQueue::getPendingOrders() {
    // Caller must hold the mutex
    std::vector<Order*> pending;
    for (auto& order : m_orders) {
        if (order.status == OrderStatus::PENDING) {
            pending.push_back(&order);
        }
    }
    return pending;
}

Order OrderQueue::removeOrder(int orderId) {
    // Caller must hold the mutex
    for (auto it = m_orders.begin(); it != m_orders.end(); ++it) {
        if (it->orderId == orderId) {
            Order o = std::move(*it);
            m_orders.erase(it);
            return o;
        }
    }
    throw std::runtime_error("Order not found: " + std::to_string(orderId));
}

int OrderQueue::pendingCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    int count = 0;
    for (const auto& o : m_orders) {
        if (o.status == OrderStatus::PENDING) ++count;
    }
    return count;
}

std::vector<Order> OrderQueue::getAllOrders() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return std::vector<Order>(m_orders.begin(), m_orders.end());
}

void OrderQueue::waitForOrder(std::unique_lock<std::mutex>& lock) {
    m_cv.wait(lock, [this]() {
        if (m_stop) return true;
        for (const auto& o : m_orders) {
            if (o.status == OrderStatus::PENDING) return true;
        }
        return false;
    });
}

void OrderQueue::notifyNewOrder() {
    m_cv.notify_all();
}

std::mutex& OrderQueue::getMutex() {
    return m_mutex;
}

bool OrderQueue::shouldStop() const {
    return m_stop;
}

void OrderQueue::setStop(bool stop) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_stop = stop;
    }
    m_cv.notify_all();
}

} // namespace restaurant
