#pragma once
#include "model/Customer.h"
#include <memory>

namespace restaurant {

/**
 * @brief Controller for individual customer process logic.
 *
 * In this MVC design, the actual thread logic is in SimulationController,
 * but this class provides helper methods for customer state management
 * and can be extended for per-customer behavior modifications.
 */
class CustomerController {
public:
    CustomerController() = default;

    /// Get a display string for a customer's current status.
    static std::string getStatusString(const Customer& customer);

    /// Get progress percentage for current state (0.0 to 1.0).
    static float getStateProgress(const Customer& customer, double currentSimTime);
};

} // namespace restaurant
