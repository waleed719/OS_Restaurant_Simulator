#pragma once
#include <string>
#include <vector>
#include <mutex>

namespace restaurant {

/**
 * @brief Represents a single dish on the restaurant menu.
 */
struct MenuItem {
    int         id;
    std::string name;
    double      price;
    int         prepTimeSeconds;   // Simulated preparation time
    int         priority;          // Higher = more complex / VIP
    std::string category;          // e.g., "Appetizer", "Main", "Dessert"
};

/**
 * @brief Thread-safe menu providing the list of available dishes.
 *
 * The menu is a shared resource that customers read from concurrently.
 * A mutex protects modifications (though in this simulator the menu
 * is mostly read-only after initialization).
 */
class Menu {
public:
    Menu();

    /// Get a copy of all menu items (thread-safe read).
    std::vector<MenuItem> getItems() const;

    /// Get a specific item by ID.
    MenuItem getItem(int id) const;

    /// Get the total number of items.
    int size() const;

    /// Select random items for an order (1-3 items).
    std::vector<MenuItem> selectRandomItems() const;

private:
    void initializeMenu();

    mutable std::mutex          m_mutex;
    std::vector<MenuItem>       m_items;
};

} // namespace restaurant
