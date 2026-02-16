#pragma once
#include "controller/SimulationController.h"

namespace restaurant {

/**
 * @brief Visual 2D representation of the restaurant with tables and kitchen.
 */
class RestaurantView {
public:
    static void render(SimulationController& controller);
};

} // namespace restaurant
