#include "controller/KitchenController.h"
#include <sstream>

namespace restaurant {

std::string KitchenController::getChefStatus(const Chef& chef) {
    std::ostringstream oss;
    oss << "Chef #" << chef.id;
    if (chef.isBusy) {
        oss << " — Preparing Order #" << chef.currentOrderId
            << " (" << chef.currentOrderItems << ")";
    } else {
        oss << " — Idle";
    }
    oss << " | Completed: " << chef.ordersCompleted;
    return oss.str();
}

} // namespace restaurant
