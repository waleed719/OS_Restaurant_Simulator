#include "view/MainView.h"
#include "view/RestaurantView.h"
#include "view/OrderQueueView.h"
#include "view/CustomerStatusView.h"
#include "view/SchedulingView.h"
#include "view/StatisticsView.h"
#include "view/LogView.h"
#include "controller/SchedulerController.h"
#include "imgui.h"

namespace restaurant {

MainView::MainView(SimulationController& controller)
    : m_controller(controller)
{}

void MainView::render() {
    renderMenuBar();

    // Render all sub-views as individual windows
    renderControlPanel();
    RestaurantView::render(m_controller);
    OrderQueueView::render(m_controller);
    CustomerStatusView::render(m_controller);
    SchedulingView::render(m_controller);
    StatisticsView::render(m_controller);
    LogView::render();

    if (m_showDemo) {
        ImGui::ShowDemoWindow(&m_showDemo);
    }
}

void MainView::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Reset Simulation")) {
                m_controller.reset();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                exit(0);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("ImGui Demo", nullptr, &m_showDemo);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About")) {}
            ImGui::EndMenu();
        }

        // Right-aligned sim time
        float simTime = static_cast<float>(m_controller.getSimulationTime());
        char buf[64];
        snprintf(buf, sizeof(buf), "Sim Time: %.1fs  |  Wall: %.1fs",
                 simTime, static_cast<float>(m_controller.getElapsedWallTime()));
        float textWidth = ImGui::CalcTextSize(buf).x;
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - textWidth - 10);
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "%s", buf);

        ImGui::EndMainMenuBar();
    }
}

void MainView::renderControlPanel() {
    ImGui::Begin("Simulation Control", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.9f, 0.9f, 0.9f, 1.0f));
    ImGui::Text("RESTAURANT SIMULATOR");
    ImGui::PopStyleColor();
    ImGui::Separator();

    bool isRunning = m_controller.isRunning();
    bool isComplete = m_controller.isSimulationComplete();

    // Configuration (only when not running)
    if (!isRunning) {
        ImGui::Text("Configuration");
        ImGui::SliderInt("Customers", &m_config.numCustomers, 1, 20);
        ImGui::SliderInt("Chefs", &m_config.numChefs, 1, 5);
        ImGui::SliderInt("Seats", &m_config.seatingCapacity, 1, 20);
        ImGui::SliderFloat("Speed", &m_config.speedMultiplier, 0.5f, 10.0f, "%.1fx");

        // Algorithm selector
        static int algoIdx = 0;
        const char* algos[] = { "FCFS", "SJF", "Priority" };
        ImGui::Combo("Algorithm", &algoIdx, algos, 3);
        m_config.algorithm = SchedulerController::indexToAlgorithm(algoIdx);

        ImGui::Spacing();

        // Start button
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.8f, 0.3f, 1.0f));
        if (ImGui::Button("Start Simulation", ImVec2(200, 35))) {
            m_controller.start(m_config);
        }
        ImGui::PopStyleColor(2);
    } else {
        // Running state
        ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.3f, 1.0f), "RUNNING");
        ImGui::SameLine();
        ImGui::Text("(%d/%d customers completed)",
                     m_controller.getCompletedCustomers(),
                     m_controller.getConfig().numCustomers);

        // Stop button
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));
        if (ImGui::Button("Stop Simulation", ImVec2(200, 35))) {
            m_controller.stop();
        }
        ImGui::PopStyleColor(2);
    }

    if (isComplete) {
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f),
                           "Simulation Complete!");

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.8f, 1.0f));
        if (ImGui::Button("Reset & Reconfigure", ImVec2(200, 30))) {
            m_controller.reset();
        }
        ImGui::PopStyleColor();
    }

    ImGui::End();
}

} // namespace restaurant
