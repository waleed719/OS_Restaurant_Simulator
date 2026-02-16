/**
 * @file test_main.cpp
 * @brief Test runner for all unit and integration tests.
 */

#include <iostream>

// Forward declarations
void runSchedulerTests();
void runSynchronizationTests();
void runIntegrationTests();

int main() {
    std::cout << "╔══════════════════════════════════════════════╗\n";
    std::cout << "║  Multi-Process Restaurant Simulator Tests   ║\n";
    std::cout << "╚══════════════════════════════════════════════╝\n";

    runSchedulerTests();
    runSynchronizationTests();
    runIntegrationTests();

    std::cout << "╔══════════════════════════════════════════════╗\n";
    std::cout << "║  ALL TESTS PASSED SUCCESSFULLY              ║\n";
    std::cout << "╚══════════════════════════════════════════════╝\n";

    return 0;
}
