#include "view/SchedulingView.h"
#include "controller/SchedulerController.h"
#include "imgui.h"
#include <algorithm>

namespace restaurant {

void SchedulingView::render(SimulationController& controller) {
    ImGui::Begin("Scheduling Analysis");

    auto& scheduler = controller.getScheduler();
    auto currentAlgo = scheduler.getAlgorithm();

    ImGui::Text("Current Algorithm: %s",
                schedulingAlgorithmToString(currentAlgo));
    ImGui::Separator();

    // Current run stats
    auto stats = scheduler.getStats();
    ImGui::Text("Current Run Statistics:");
    ImGui::Indent();
    ImGui::Text("Orders Completed: %d", stats.totalOrders);
    ImGui::Text("Avg Wait Time:    %.2fs", stats.avgWaitTime);
    ImGui::Text("Max Wait Time:    %.2fs", stats.maxWaitTime);
    ImGui::Text("Min Wait Time:    %.2fs", stats.minWaitTime);
    ImGui::Text("Throughput:       %.2f orders/s", stats.throughput);
    ImGui::Unindent();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ─── Algorithm Comparison ────────────────────────────────────
    ImGui::Text("Algorithm Comparison (from completed runs):");
    auto& history = scheduler.getHistoricalStats();

    if (history.empty()) {
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
            "Run simulations with different algorithms to see comparison data.");
    } else {
        // Comparison table
        if (ImGui::BeginTable("AlgoCompare", 6,
                ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {

            ImGui::TableSetupColumn("Algorithm");
            ImGui::TableSetupColumn("Orders");
            ImGui::TableSetupColumn("Avg Wait");
            ImGui::TableSetupColumn("Max Wait");
            ImGui::TableSetupColumn("Min Wait");
            ImGui::TableSetupColumn("Throughput");
            ImGui::TableHeadersRow();

            for (auto& [algo, st] : history) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%s", schedulingAlgorithmToString(algo));
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%d", st.totalOrders);
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%.2fs", st.avgWaitTime);
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%.2fs", st.maxWaitTime);
                ImGui::TableSetColumnIndex(4);
                ImGui::Text("%.2fs", st.minWaitTime);
                ImGui::TableSetColumnIndex(5);
                ImGui::Text("%.2f/s", st.throughput);
            }
            ImGui::EndTable();
        }

        // ─── Bar Chart: Average Wait Times ──────────────────────
        ImGui::Spacing();
        ImGui::Text("Average Wait Time Comparison:");

        float maxWait = 0;
        for (auto& [algo, st] : history) {
            maxWait = std::max(maxWait, static_cast<float>(st.avgWaitTime));
        }
        if (maxWait < 1.0f) maxWait = 1.0f;

        for (auto& [algo, st] : history) {
            float ratio = static_cast<float>(st.avgWaitTime) / maxWait;
            char overlay[64];
            snprintf(overlay, sizeof(overlay), "%.2fs", st.avgWaitTime);

            ImGui::PushID(static_cast<int>(algo));

            // Color based on algorithm
            ImVec4 barColor;
            switch (algo) {
                case SchedulingAlgorithm::FCFS:
                    barColor = ImVec4(0.3f, 0.6f, 1.0f, 0.8f); break;
                case SchedulingAlgorithm::SJF:
                    barColor = ImVec4(0.3f, 0.9f, 0.3f, 0.8f); break;
                case SchedulingAlgorithm::PRIORITY:
                    barColor = ImVec4(1.0f, 0.5f, 0.2f, 0.8f); break;
            }

            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, barColor);
            ImGui::ProgressBar(ratio, ImVec2(-1, 20), overlay);
            ImGui::PopStyleColor();

            ImGui::SameLine();
            const char* name = schedulingAlgorithmToString(algo);
            ImGui::Text("%s", name);

            ImGui::PopID();
        }
    }

    ImGui::End();
}

} // namespace restaurant
