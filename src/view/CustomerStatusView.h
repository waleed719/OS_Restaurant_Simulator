#pragma once
#include "controller/SimulationController.h"

namespace restaurant {

class CustomerStatusView {
public:
    static void render(SimulationController& controller);
};

} // namespace restaurant
