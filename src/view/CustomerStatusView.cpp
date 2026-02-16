#include "view/CustomerStatusView.h"
#include "controller/CustomerController.h"
#include "imgui.h"

namespace restaurant {

void CustomerStatusView::render(SimulationController& controller) {
    ImGui::Begin("Customer Status");

    for (auto& customer : controller.getCustomers()) {
        int id = customer->getId();
        CustomerState state = customer->getState();
        auto sc = customerStateColor(state);

        ImGui::PushID(id);

        // Colored state indicator
        ImVec4 color(sc.r, sc.g, sc.b, sc.a);
        ImGui::TextColored(color, "●");
        ImGui::SameLine();

        // Customer header
        char header[64];
        snprintf(header, sizeof(header), "Customer #%d — %s",
                 id, customerStateToString(state));

        if (ImGui::CollapsingHeader(header,
                ImGuiTreeNodeFlags_DefaultOpen)) {

            ImGui::Indent(20);

            // Progress bar
            float progress = CustomerController::getStateProgress(
                *customer, controller.getSimulationTime());
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram,
                                  ImVec4(sc.r, sc.g, sc.b, 0.8f));
            ImGui::ProgressBar(progress, ImVec2(-1, 12));
            ImGui::PopStyleColor();

            // Details
            if (customer->getSeatNumber() > 0)
                ImGui::Text("Seat: %d", customer->getSeatNumber());

            if (customer->getArrivalTime() > 0)
                ImGui::Text("Arrived: %.1fs", customer->getArrivalTime());

            if (customer->getOrder().orderId > 0) {
                ImGui::Text("Order #%d: %s",
                            customer->getOrder().orderId,
                            customer->getOrder().getItemNames().c_str());
                ImGui::Text("Prep time: %ds | Priority: %d",
                            customer->getOrder().totalPrepTime,
                            customer->getOrder().priority);
            }

            if (customer->getServedTime() > 0) {
                double waitTime = customer->getServedTime() -
                                  customer->getOrderedTime();
                ImGui::Text("Wait time: %.1fs", waitTime);
            }

            if (customer->getTotalTime() > 0) {
                ImGui::Text("Total time: %.1fs", customer->getTotalTime());
            }

            ImGui::Unindent(20);
        }

        ImGui::PopID();
    }

    ImGui::End();
}

} // namespace restaurant
