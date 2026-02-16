/**
 * @file test_synchronization.cpp
 * @brief Unit tests for thread-safe access to shared resources.
 */

#include "model/Order.h"
#include "model/Menu.h"
#include <cassert>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <set>
#include <semaphore>

void testConcurrentOrderInsertion() {
    std::cout << "  [TEST] Concurrent order insertion... ";

    restaurant::OrderQueue queue;
    const int NUM_THREADS = 10;
    const int ORDERS_PER_THREAD = 50;

    std::vector<std::thread> threads;
    for (int t = 0; t < NUM_THREADS; ++t) {
        threads.emplace_back([&queue, t]() {
            for (int i = 0; i < ORDERS_PER_THREAD; ++i) {
                restaurant::Order o;
                o.customerId = t * 100 + i;
                o.totalPrepTime = 5;
                o.priority = 1;
                o.placedTime = static_cast<double>(t * ORDERS_PER_THREAD + i);
                o.status = restaurant::OrderStatus::PENDING;
                queue.pushOrder(o);
            }
        });
    }
    for (auto& t : threads) t.join();

    auto allOrders = queue.getAllOrders();
    assert(static_cast<int>(allOrders.size()) == NUM_THREADS * ORDERS_PER_THREAD);

    std::set<int> ids;
    for (const auto& o : allOrders) ids.insert(o.orderId);
    assert(static_cast<int>(ids.size()) == NUM_THREADS * ORDERS_PER_THREAD);

    std::cout << "PASSED\n";
}

void testConcurrentMenuAccess() {
    std::cout << "  [TEST] Concurrent menu access... ";

    restaurant::Menu menu;
    const int NUM_THREADS = 20;
    std::atomic<int> totalReads(0);

    std::vector<std::thread> threads;
    for (int t = 0; t < NUM_THREADS; ++t) {
        threads.emplace_back([&menu, &totalReads]() {
            for (int i = 0; i < 100; ++i) {
                auto items = menu.getItems();
                assert(!items.empty());
                auto selected = menu.selectRandomItems();
                assert(!selected.empty());
                totalReads++;
            }
        });
    }
    for (auto& t : threads) t.join();

    assert(totalReads == NUM_THREADS * 100);
    std::cout << "PASSED\n";
}

void testOrderQueueConditionVariable() {
    std::cout << "  [TEST] Order queue condition variable... ";

    restaurant::OrderQueue queue;
    std::atomic<bool> orderReceived(false);

    std::thread consumer([&]() {
        std::unique_lock<std::mutex> lock(queue.getMutex());
        queue.waitForOrder(lock);
        if (!queue.shouldStop()) {
            auto pending = queue.getPendingOrders();
            assert(!pending.empty());
            orderReceived = true;
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    restaurant::Order o;
    o.customerId = 1;
    o.totalPrepTime = 5;
    o.status = restaurant::OrderStatus::PENDING;
    queue.pushOrder(o);

    consumer.join();
    assert(orderReceived);

    std::cout << "PASSED\n";
}

void testSemaphoreSeating() {
    std::cout << "  [TEST] Semaphore-based seating limit... ";

    const int SEATS = 3;
    const int CUSTOMERS = 6;
    std::counting_semaphore<> seatSemaphore(SEATS);

    std::atomic<int> maxConcurrent(0);
    std::atomic<int> currentSeated(0);

    std::vector<std::thread> threads;
    for (int i = 0; i < CUSTOMERS; ++i) {
        threads.emplace_back([&]() {
            seatSemaphore.acquire();

            int seated = ++currentSeated;
            int expected = maxConcurrent.load();
            while (seated > expected) {
                maxConcurrent.compare_exchange_weak(expected, seated);
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(50));

            --currentSeated;
            seatSemaphore.release();
        });
    }
    for (auto& t : threads) t.join();

    assert(maxConcurrent <= SEATS);

    std::cout << "PASSED\n";
}

void runSynchronizationTests() {
    std::cout << "\n=== Synchronization Unit Tests ===\n";
    testConcurrentOrderInsertion();
    testConcurrentMenuAccess();
    testOrderQueueConditionVariable();
    testSemaphoreSeating();
    std::cout << "=== All Synchronization Tests PASSED ===\n\n";
}
