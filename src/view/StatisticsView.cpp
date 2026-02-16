#include "view/StatisticsView.h"
#include "imgui.h"
#include <algorithm>

namespace restaurant {

void StatisticsView::render(SimulationController& controller) {
    ImGui::Begin("Statistics Dashboard");

    if (!controller.isRunning() && !controller.isSimulationComplete()) {
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
            "Start a simulation to see statistics.");
        ImGui::End();
        return;
    }

    auto& customers = controller.getCustomers();
    auto& kitchen = controller.getKitchen();
    const auto& config = controller.getConfig();

    // ─── Overview Metrics ────────────────────────────────────────
    ImGui::Text("Simulation Overview");
    ImGui::Separator();

    int completed = controller.getCompletedCustomers();
    int total = config.numCustomers;

    // Overall progress
    float overallProgress = total > 0 ?
        static_cast<float>(completed) / total : 0;
    char progressText[32];
    snprintf(progressText, sizeof(progressText), "%d / %d", completed, total);
    ImGui::ProgressBar(overallProgress, ImVec2(-1, 20), progressText);
    ImGui::Text("Customers Served");

    ImGui::Spacing();

    // Metric cards
    if (ImGui::BeginTable("Metrics", 3, ImGuiTableFlags_None)) {
        ImGui::TableNextRow();

        ImGui::TableSetColumnIndex(0);
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "Simulation Time");
        ImGui::Text("%.1f s", controller.getSimulationTime());

        ImGui::TableSetColumnIndex(1);
        ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.4f, 1.0f), "Kitchen Utilization");
        ImGui::Text("%.0f%%", kitchen.getUtilization() * 100);

        ImGui::TableSetColumnIndex(2);
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.4f, 1.0f), "Orders Completed");
        ImGui::Text("%d", kitchen.getTotalOrdersCompleted());

        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ─── Per-customer timing ─────────────────────────────────────
    ImGui::Text("Customer Timing Breakdown");

    if (ImGui::BeginTable("CustomerTiming", 6,
            ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {

        ImGui::TableSetupColumn("Customer");
        ImGui::TableSetupColumn("Arrival");
        ImGui::TableSetupColumn("Seated");
        ImGui::TableSetupColumn("Ordered");
        ImGui::TableSetupColumn("Served");
        ImGui::TableSetupColumn("Left");
        ImGui::TableHeadersRow();

        for (auto& c : customers) {
            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            ImGui::Text("C%d", c->getId());

            ImGui::TableSetColumnIndex(1);
            if (c->getArrivalTime() > 0)
                ImGui::Text("%.1fs", c->getArrivalTime());
            else ImGui::Text("-");

            ImGui::TableSetColumnIndex(2);
            if (c->getSeatedTime() > 0)
                ImGui::Text("%.1fs", c->getSeatedTime());
            else ImGui::Text("-");

            ImGui::TableSetColumnIndex(3);
            if (c->getOrderedTime() > 0)
                ImGui::Text("%.1fs", c->getOrderedTime());
            else ImGui::Text("-");

            ImGui::TableSetColumnIndex(4);
            if (c->getServedTime() > 0)
                ImGui::Text("%.1fs", c->getServedTime());
            else ImGui::Text("-");

            ImGui::TableSetColumnIndex(5);
            if (c->getLeftTime() > 0)
                ImGui::Text("%.1fs", c->getLeftTime());
            else ImGui::Text("-");
        }

        ImGui::EndTable();
    }

    // ─── Summary stats if complete ───────────────────────────────
    if (controller.isSimulationComplete()) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Text("Final Summary");

        auto stats = controller.getScheduler().getStats();

        ImGui::BulletText("Algorithm: %s",
            schedulingAlgorithmToString(controller.getScheduler().getAlgorithm()));
        ImGui::BulletText("Total Simulation Time: %.2fs",
            stats.totalSimTime);
        ImGui::BulletText("Average Wait Time: %.2fs",
            stats.avgWaitTime);
        ImGui::BulletText("Max Wait Time: %.2fs",
            stats.maxWaitTime);
        ImGui::BulletText("Min Wait Time: %.2fs",
            stats.minWaitTime);
        ImGui::BulletText("Throughput: %.2f orders/sec",
            stats.throughput);
    }

    ImGui::End();
}

} // namespace restaurant
