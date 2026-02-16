/**
 * @file test_scheduler.cpp
 * @brief Unit tests for the Scheduler model (FCFS, SJF, Priority).
 */

#include "model/Scheduler.h"
#include "model/Order.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <set>

void testFCFS() {
    std::cout << "  [TEST] FCFS scheduling... ";

    restaurant::Scheduler scheduler(restaurant::SchedulingAlgorithm::FCFS);

    restaurant::Order o1, o2, o3;
    o1.orderId = 1; o1.placedTime = 1.0; o1.totalPrepTime = 10; o1.priority = 1;
    o1.status = restaurant::OrderStatus::PENDING;
    o2.orderId = 2; o2.placedTime = 2.0; o2.totalPrepTime = 5;  o2.priority = 3;
    o2.status = restaurant::OrderStatus::PENDING;
    o3.orderId = 3; o3.placedTime = 3.0; o3.totalPrepTime = 3;  o3.priority = 2;
    o3.status = restaurant::OrderStatus::PENDING;

    std::vector<restaurant::Order*> pending = {&o2, &o3, &o1};
    auto* selected = scheduler.selectNextOrder(pending);
    assert(selected != nullptr);
    assert(selected->orderId == 1);

    pending = {&o2, &o3};
    selected = scheduler.selectNextOrder(pending);
    assert(selected->orderId == 2);

    std::cout << "PASSED\n";
}

void testSJF() {
    std::cout << "  [TEST] SJF scheduling... ";

    restaurant::Scheduler scheduler(restaurant::SchedulingAlgorithm::SJF);

    restaurant::Order o1, o2, o3;
    o1.orderId = 1; o1.placedTime = 1.0; o1.totalPrepTime = 10; o1.priority = 1;
    o1.status = restaurant::OrderStatus::PENDING;
    o2.orderId = 2; o2.placedTime = 2.0; o2.totalPrepTime = 5;  o2.priority = 3;
    o2.status = restaurant::OrderStatus::PENDING;
    o3.orderId = 3; o3.placedTime = 3.0; o3.totalPrepTime = 3;  o3.priority = 2;
    o3.status = restaurant::OrderStatus::PENDING;

    std::vector<restaurant::Order*> pending = {&o1, &o2, &o3};
    auto* selected = scheduler.selectNextOrder(pending);
    assert(selected != nullptr);
    assert(selected->orderId == 3);

    pending = {&o1, &o2};
    selected = scheduler.selectNextOrder(pending);
    assert(selected->orderId == 2);

    std::cout << "PASSED\n";
}

void testPriority() {
    std::cout << "  [TEST] Priority scheduling... ";

    restaurant::Scheduler scheduler(restaurant::SchedulingAlgorithm::PRIORITY);

    restaurant::Order o1, o2, o3;
    o1.orderId = 1; o1.placedTime = 1.0; o1.totalPrepTime = 10; o1.priority = 1;
    o1.status = restaurant::OrderStatus::PENDING;
    o2.orderId = 2; o2.placedTime = 2.0; o2.totalPrepTime = 5;  o2.priority = 3;
    o2.status = restaurant::OrderStatus::PENDING;
    o3.orderId = 3; o3.placedTime = 3.0; o3.totalPrepTime = 3;  o3.priority = 2;
    o3.status = restaurant::OrderStatus::PENDING;

    std::vector<restaurant::Order*> pending = {&o1, &o3, &o2};
    auto* selected = scheduler.selectNextOrder(pending);
    assert(selected != nullptr);
    assert(selected->orderId == 2);

    pending = {&o1, &o3};
    selected = scheduler.selectNextOrder(pending);
    assert(selected->orderId == 3);

    std::cout << "PASSED\n";
}

void testEmptyQueue() {
    std::cout << "  [TEST] Empty queue handling... ";

    restaurant::Scheduler scheduler(restaurant::SchedulingAlgorithm::FCFS);
    std::vector<restaurant::Order*> pending;
    auto* selected = scheduler.selectNextOrder(pending);
    assert(selected == nullptr);

    std::cout << "PASSED\n";
}

void testStatistics() {
    std::cout << "  [TEST] Statistics tracking... ";

    restaurant::Scheduler scheduler(restaurant::SchedulingAlgorithm::FCFS);

    restaurant::Order o1;
    o1.orderId = 1; o1.placedTime = 1.0; o1.readyTime = 5.0; o1.completedTime = 6.0;
    scheduler.recordOrderCompletion(o1);

    restaurant::Order o2;
    o2.orderId = 2; o2.placedTime = 2.0; o2.readyTime = 8.0; o2.completedTime = 9.0;
    scheduler.recordOrderCompletion(o2);

    scheduler.finalizeStats(10.0);
    auto stats = scheduler.getStats();
    assert(stats.totalOrders == 2);
    assert(stats.avgWaitTime > 0);
    assert(stats.throughput > 0);

    std::cout << "PASSED\n";
}

void runSchedulerTests() {
    std::cout << "\n=== Scheduler Unit Tests ===\n";
    testFCFS();
    testSJF();
    testPriority();
    testEmptyQueue();
    testStatistics();
    std::cout << "=== All Scheduler Tests PASSED ===\n\n";
}
