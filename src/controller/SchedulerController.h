#pragma once
#include "controller/SimulationController.h"
#include "model/Scheduler.h"

namespace restaurant {

/**
 * @brief Controller for scheduling algorithm evaluation.
 *
 * Runs batch evaluation by executing the simulation multiple times
 * with different scheduling algorithms and collecting comparison data.
 */
class SchedulerController {
public:
    SchedulerController() = default;

    /// Get the algorithm names for UI display.
    static const char* getAlgorithmName(int index);
    static int getAlgorithmCount() { return 3; }
    static SchedulingAlgorithm indexToAlgorithm(int index);
};

} // namespace restaurant
