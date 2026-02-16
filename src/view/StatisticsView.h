#pragma once
#include "controller/SimulationController.h"

namespace restaurant {

class StatisticsView {
public:
    static void render(SimulationController& controller);
};

} // namespace restaurant
