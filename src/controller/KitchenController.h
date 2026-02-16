#pragma once
#include "model/Kitchen.h"
#include "model/Scheduler.h"

namespace restaurant {

/**
 * @brief Controller providing kitchen status info for the view layer.
 */
class KitchenController {
public:
    KitchenController() = default;

    /// Get formatted chef status string.
    static std::string getChefStatus(const Chef& chef);
};

} // namespace restaurant
