#pragma once
#include "controller/SimulationController.h"

namespace restaurant {

/**
 * @brief Main ImGui view that hosts all sub-panels in a dockable layout.
 */
class MainView {
public:
    MainView(SimulationController& controller);

    /// Render the entire UI (called once per frame).
    void render();

private:
    void renderMenuBar();
    void renderControlPanel();

    SimulationController& m_controller;
    SimulationConfig      m_config;
    bool                  m_showDemo = false;
};

} // namespace restaurant
