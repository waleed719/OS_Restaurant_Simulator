#pragma once
#include "controller/SimulationController.h"

namespace restaurant {

class OrderQueueView {
public:
    static void render(SimulationController& controller);
};

} // namespace restaurant
