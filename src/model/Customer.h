#pragma once
#include "model/Order.h"
#include <string>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <atomic>

namespace restaurant {

/**
 * @brief State machine for a customer's lifecycle in the restaurant.
 */
enum class CustomerState {
    ARRIVING,
    WAITING_FOR_SEAT,
    BROWSING_MENU,
    ORDERING,
    WAITING_FOR_FOOD,
    EATING,
    LEAVING,
    LEFT
};

inline const char* customerStateToString(CustomerState s) {
    switch (s) {
        case CustomerState::ARRIVING:         return "Arriving";
        case CustomerState::WAITING_FOR_SEAT: return "Waiting for Seat";
        case CustomerState::BROWSING_MENU:    return "Browsing Menu";
        case CustomerState::ORDERING:         return "Ordering";
        case CustomerState::WAITING_FOR_FOOD: return "Waiting for Food";
        case CustomerState::EATING:           return "Eating";
        case CustomerState::LEAVING:          return "Leaving";
        case CustomerState::LEFT:             return "Left";
        default:                              return "Unknown";
    }
}

/**
 * @brief Color associated with each customer state for visualization.
 */
struct StateColor {
    float r, g, b, a;
};

inline StateColor customerStateColor(CustomerState s) {
    switch (s) {
        case CustomerState::ARRIVING:         return {0.5f, 0.5f, 0.5f, 1.0f};  // Gray
        case CustomerState::WAITING_FOR_SEAT: return {1.0f, 0.6f, 0.0f, 1.0f};  // Orange
        case CustomerState::BROWSING_MENU:    return {0.2f, 0.6f, 1.0f, 1.0f};  // Blue
        case CustomerState::ORDERING:         return {0.8f, 0.8f, 0.0f, 1.0f};  // Yellow
        case CustomerState::WAITING_FOR_FOOD: return {1.0f, 0.4f, 0.4f, 1.0f};  // Red
        case CustomerState::EATING:           return {0.2f, 0.8f, 0.2f, 1.0f};  // Green
        case CustomerState::LEAVING:          return {0.6f, 0.3f, 0.8f, 1.0f};  // Purple
        case CustomerState::LEFT:             return {0.3f, 0.3f, 0.3f, 1.0f};  // Dark gray
        default:                              return {1.0f, 1.0f, 1.0f, 1.0f};
    }
}

/**
 * @brief Represents a customer in the restaurant simulation.
 *
 * Each customer runs as a separate thread, transitioning through
 * states from ARRIVING to LEFT. Synchronization with the kitchen
 * is done via condition variables on the order.
 */
class Customer {
public:
    Customer(int id);

    int  getId() const { return m_id; }
    CustomerState getState() const { return m_state; }
    void setState(CustomerState state);

    int  getSeatNumber() const { return m_seatNumber; }
    void setSeatNumber(int seat) { m_seatNumber = seat; }

    Order& getOrder() { return m_order; }
    const Order& getOrder() const { return m_order; }
    void setOrder(const Order& order) { m_order = order; }

    // Timing
    double getArrivalTime() const    { return m_arrivalTime; }
    void   setArrivalTime(double t)  { m_arrivalTime = t; }
    double getSeatedTime() const     { return m_seatedTime; }
    void   setSeatedTime(double t)   { m_seatedTime = t; }
    double getOrderedTime() const    { return m_orderedTime; }
    void   setOrderedTime(double t)  { m_orderedTime = t; }
    double getServedTime() const     { return m_servedTime; }
    void   setServedTime(double t)   { m_servedTime = t; }
    double getLeftTime() const       { return m_leftTime; }
    void   setLeftTime(double t)     { m_leftTime = t; }

    double getTotalTime() const;

    // Condition variable for food ready notification
    std::mutex              foodMutex;
    std::condition_variable foodCv;
    std::atomic<bool>       foodReady;

    // State change tracking for log
    double lastStateChangeTime;

private:
    int                 m_id;
    CustomerState       m_state;
    int                 m_seatNumber;
    Order               m_order;

    double              m_arrivalTime;
    double              m_seatedTime;
    double              m_orderedTime;
    double              m_servedTime;
    double              m_leftTime;
};

} // namespace restaurant
