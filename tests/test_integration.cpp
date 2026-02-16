/**
 * @file test_integration.cpp
 * @brief Integration tests for the full simulation pipeline.
 */

#include "controller/SimulationController.h"
#include <cassert>
#include <iostream>
#include <thread>
#include <chrono>

void testFullSimulation() {
    std::cout << "  [TEST] Full simulation (5 customers, 1 chef, FCFS)... ";

    restaurant::SimulationController controller;
    restaurant::SimulationConfig config;
    config.numCustomers = 5;
    config.numChefs = 1;
    config.seatingCapacity = 10;
    config.speedMultiplier = 20.0f;
    config.algorithm = restaurant::SchedulingAlgorithm::FCFS;

    controller.start(config);

    auto start = std::chrono::steady_clock::now();
    while (!controller.isSimulationComplete()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (std::chrono::duration_cast<std::chrono::seconds>(elapsed).count() > 30) {
            controller.stop();
            assert(false && "Simulation timed out");
        }
    }

    assert(controller.getCompletedCustomers() == 5);
    for (auto& c : controller.getCustomers()) {
        assert(c->getState() == restaurant::CustomerState::LEFT);
        assert(c->getTotalTime() > 0);
    }

    controller.stop();
    std::cout << "PASSED\n";
}

void testMultipleChefs() {
    std::cout << "  [TEST] Multiple chefs (5 customers, 3 chefs, SJF)... ";

    restaurant::SimulationController controller;
    restaurant::SimulationConfig config;
    config.numCustomers = 5;
    config.numChefs = 3;
    config.seatingCapacity = 10;
    config.speedMultiplier = 20.0f;
    config.algorithm = restaurant::SchedulingAlgorithm::SJF;

    controller.start(config);

    auto start = std::chrono::steady_clock::now();
    while (!controller.isSimulationComplete()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (std::chrono::duration_cast<std::chrono::seconds>(elapsed).count() > 30) {
            controller.stop();
            assert(false && "Simulation timed out");
        }
    }

    assert(controller.getCompletedCustomers() == 5);
    controller.stop();
    std::cout << "PASSED\n";
}

void testLimitedSeating() {
    std::cout << "  [TEST] Limited seating (8 customers, 3 seats)... ";

    restaurant::SimulationController controller;
    restaurant::SimulationConfig config;
    config.numCustomers = 8;
    config.numChefs = 2;
    config.seatingCapacity = 3;
    config.speedMultiplier = 20.0f;
    config.algorithm = restaurant::SchedulingAlgorithm::PRIORITY;

    controller.start(config);

    auto start = std::chrono::steady_clock::now();
    while (!controller.isSimulationComplete()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (std::chrono::duration_cast<std::chrono::seconds>(elapsed).count() > 60) {
            controller.stop();
            assert(false && "Simulation timed out");
        }
    }

    assert(controller.getCompletedCustomers() == 8);
    controller.stop();
    std::cout << "PASSED\n";
}

void runIntegrationTests() {
    std::cout << "\n=== Integration Tests ===\n";
    testFullSimulation();
    testMultipleChefs();
    testLimitedSeating();
    std::cout << "=== All Integration Tests PASSED ===\n\n";
}
