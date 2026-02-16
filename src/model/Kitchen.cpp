#include "model/Kitchen.h"

namespace restaurant {

Kitchen::Kitchen(int numChefs)
    : m_totalCompleted(0)
{
    setNumChefs(numChefs);
}

void Kitchen::setNumChefs(int n) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_chefs.clear();
    for (int i = 0; i < n; ++i) {
        m_chefs.emplace_back(i + 1);
    }
}

int Kitchen::getNumChefs() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return static_cast<int>(m_chefs.size());
}

double Kitchen::getUtilization() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_chefs.empty()) return 0;
    int busy = 0;
    for (const auto& chef : m_chefs) {
        if (chef.isBusy) ++busy;
    }
    return static_cast<double>(busy) / m_chefs.size();
}

void Kitchen::reset() {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& chef : m_chefs) {
        chef.isBusy = false;
        chef.currentOrderId = -1;
        chef.currentOrderItems.clear();
        chef.startTime = 0;
        chef.ordersCompleted = 0;
    }
    m_totalCompleted = 0;
}

} // namespace restaurant
