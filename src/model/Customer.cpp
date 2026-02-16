#include "model/Customer.h"

namespace restaurant {

Customer::Customer(int id)
    : m_id(id), m_state(CustomerState::ARRIVING), m_seatNumber(-1),
      m_arrivalTime(0), m_seatedTime(0), m_orderedTime(0),
      m_servedTime(0), m_leftTime(0),
      foodReady(false), lastStateChangeTime(0)
{}

void Customer::setState(CustomerState state) {
    m_state = state;
}

double Customer::getTotalTime() const {
    if (m_leftTime > 0 && m_arrivalTime > 0)
        return m_leftTime - m_arrivalTime;
    return 0;
}

} // namespace restaurant
