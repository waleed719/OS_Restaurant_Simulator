#include "view/LogView.h"
#include "model/Logger.h"
#include "imgui.h"

namespace restaurant {

void LogView::render() {
    ImGui::Begin("Event Log");

    // Filter buttons
    static bool showInfo = true, showCustomer = true, showKitchen = true;
    static bool showOrder = true, showScheduler = true, showSync = true;

    ImGui::Checkbox("Info", &showInfo); ImGui::SameLine();
    ImGui::Checkbox("Customer", &showCustomer); ImGui::SameLine();
    ImGui::Checkbox("Kitchen", &showKitchen); ImGui::SameLine();
    ImGui::Checkbox("Order", &showOrder); ImGui::SameLine();
    ImGui::Checkbox("Scheduler", &showScheduler); ImGui::SameLine();
    ImGui::Checkbox("Sync", &showSync);

    if (ImGui::Button("Clear Log")) {
        Logger::instance().clear();
    }

    ImGui::Separator();

    // Scrolling log area
    ImGui::BeginChild("LogScroll", ImVec2(0, 0), false,
                       ImGuiWindowFlags_HorizontalScrollbar);

    auto entries = Logger::instance().getEntries();
    for (const auto& entry : entries) {
        // Filter check
        bool show = false;
        switch (entry.type) {
            case LogType::INFO:      show = showInfo; break;
            case LogType::CUSTOMER:  show = showCustomer; break;
            case LogType::KITCHEN:   show = showKitchen; break;
            case LogType::ORDER:     show = showOrder; break;
            case LogType::SCHEDULER: show = showScheduler; break;
            case LogType::SYNC:      show = showSync; break;
        }
        if (!show) continue;

        // Color by type
        ImVec4 color;
        switch (entry.type) {
            case LogType::INFO:
                color = ImVec4(0.8f, 0.8f, 0.8f, 1.0f); break;
            case LogType::CUSTOMER:
                color = ImVec4(0.3f, 0.8f, 1.0f, 1.0f); break;
            case LogType::KITCHEN:
                color = ImVec4(1.0f, 0.5f, 0.3f, 1.0f); break;
            case LogType::ORDER:
                color = ImVec4(1.0f, 0.9f, 0.3f, 1.0f); break;
            case LogType::SCHEDULER:
                color = ImVec4(0.6f, 1.0f, 0.6f, 1.0f); break;
            case LogType::SYNC:
                color = ImVec4(0.9f, 0.5f, 0.9f, 1.0f); break;
        }

        ImGui::TextColored(color, "[%7.1fs] %s %s",
                           entry.simTime,
                           logTypeToString(entry.type),
                           entry.message.c_str());
    }

    // Auto-scroll
    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 10)
        ImGui::SetScrollHereY(1.0f);

    ImGui::EndChild();
    ImGui::End();
}

} // namespace restaurant
