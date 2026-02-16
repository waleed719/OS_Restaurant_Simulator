#include "controller/CustomerController.h"
#include <sstream>

namespace restaurant {

std::string CustomerController::getStatusString(const Customer& customer) {
    std::ostringstream oss;
    oss << "Customer #" << customer.getId()
        << " — " << customerStateToString(customer.getState());
    if (customer.getSeatNumber() > 0) {
        oss << " (Seat " << customer.getSeatNumber() << ")";
    }
    return oss.str();
}

float CustomerController::getStateProgress(const Customer& customer, double currentSimTime) {
    // Simple progress estimate based on state
    switch (customer.getState()) {
        case CustomerState::ARRIVING:         return 0.05f;
        case CustomerState::WAITING_FOR_SEAT: return 0.15f;
        case CustomerState::BROWSING_MENU:    return 0.30f;
        case CustomerState::ORDERING:         return 0.40f;
        case CustomerState::WAITING_FOR_FOOD: return 0.55f;
        case CustomerState::EATING:           return 0.80f;
        case CustomerState::LEAVING:          return 0.95f;
        case CustomerState::LEFT:             return 1.00f;
        default:                              return 0.0f;
    }
}

} // namespace restaurant
