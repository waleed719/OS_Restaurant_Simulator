#include "view/OrderQueueView.h"
#include "imgui.h"

namespace restaurant {

void OrderQueueView::render(SimulationController& controller) {
    ImGui::Begin("Order Queue");

    ImGui::Text("Pending: %d | Total Completed: %d",
                controller.getOrderQueue().pendingCount(),
                controller.getKitchen().getTotalOrdersCompleted());
    ImGui::Separator();

    if (ImGui::BeginTable("OrderTable", 6,
            ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
            ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable)) {

        ImGui::TableSetupColumn("Order #", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Customer", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Items", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Prep Time", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Priority", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 90);
        ImGui::TableHeadersRow();

        // Show orders from customers
        for (auto& customer : controller.getCustomers()) {
            const auto& order = customer->getOrder();
            if (order.orderId == 0) continue;  // Not yet ordered

            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            ImGui::Text("#%d", order.orderId);

            ImGui::TableSetColumnIndex(1);
            ImGui::Text("C%d", order.customerId);

            ImGui::TableSetColumnIndex(2);
            ImGui::TextWrapped("%s", order.getItemNames().c_str());

            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%ds", order.totalPrepTime);

            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%d", order.priority);

            ImGui::TableSetColumnIndex(5);
            const char* statusStr = orderStatusToString(order.status);
            ImVec4 statusColor;
            switch (order.status) {
                case OrderStatus::PENDING:
                    statusColor = ImVec4(1.0f, 0.7f, 0.0f, 1.0f); break;
                case OrderStatus::PREPARING:
                    statusColor = ImVec4(0.3f, 0.7f, 1.0f, 1.0f); break;
                case OrderStatus::READY:
                    statusColor = ImVec4(0.2f, 1.0f, 0.2f, 1.0f); break;
                case OrderStatus::COMPLETED:
                    statusColor = ImVec4(0.5f, 0.5f, 0.5f, 1.0f); break;
            }
            ImGui::TextColored(statusColor, "%s", statusStr);
        }

        ImGui::EndTable();
    }

    ImGui::End();
}

} // namespace restaurant
