#include "model/Menu.h"
#include <algorithm>
#include <random>
#include <stdexcept>

namespace restaurant {

Menu::Menu() {
    initializeMenu();
}

void Menu::initializeMenu() {
    m_items = {
        {1,  "Caesar Salad",       8.99,   3, 1, "Appetizer"},
        {2,  "Garlic Bread",       5.99,   2, 1, "Appetizer"},
        {3,  "Tomato Soup",        6.99,   4, 1, "Appetizer"},
        {4,  "Grilled Chicken",   14.99,   8, 2, "Main"},
        {5,  "Beef Steak",        22.99,  12, 3, "Main"},
        {6,  "Pasta Carbonara",   12.99,   7, 2, "Main"},
        {7,  "Margherita Pizza",  11.99,   9, 2, "Main"},
        {8,  "Grilled Salmon",    18.99,  10, 3, "Main"},
        {9,  "Veggie Burger",     10.99,   6, 2, "Main"},
        {10, "Chocolate Cake",     7.99,   5, 1, "Dessert"},
        {11, "Ice Cream Sundae",   6.49,   3, 1, "Dessert"},
        {12, "Tiramisu",           8.49,   4, 2, "Dessert"},
    };
}

std::vector<MenuItem> Menu::getItems() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_items;
}

MenuItem Menu::getItem(int id) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& item : m_items) {
        if (item.id == id) return item;
    }
    throw std::runtime_error("Menu item not found: " + std::to_string(id));
}

int Menu::size() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return static_cast<int>(m_items.size());
}

std::vector<MenuItem> Menu::selectRandomItems() const {
    std::lock_guard<std::mutex> lock(m_mutex);

    static thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> countDist(1, 3);
    int count = countDist(rng);
    count = std::min(count, static_cast<int>(m_items.size()));

    // Shuffle indices and pick `count` items
    std::vector<int> indices(m_items.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::shuffle(indices.begin(), indices.end(), rng);

    std::vector<MenuItem> selected;
    for (int i = 0; i < count; ++i) {
        selected.push_back(m_items[indices[i]]);
    }
    return selected;
}

} // namespace restaurant
