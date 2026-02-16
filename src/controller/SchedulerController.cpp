#include "controller/SchedulerController.h"

namespace restaurant {

const char* SchedulerController::getAlgorithmName(int index) {
    switch (index) {
        case 0: return "FCFS (First Come First Served)";
        case 1: return "SJF (Shortest Job First)";
        case 2: return "Priority-Based";
        default: return "Unknown";
    }
}

SchedulingAlgorithm SchedulerController::indexToAlgorithm(int index) {
    switch (index) {
        case 0: return SchedulingAlgorithm::FCFS;
        case 1: return SchedulingAlgorithm::SJF;
        case 2: return SchedulingAlgorithm::PRIORITY;
        default: return SchedulingAlgorithm::FCFS;
    }
}

} // namespace restaurant
