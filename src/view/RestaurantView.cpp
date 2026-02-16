#include "view/RestaurantView.h"
#include "imgui.h"
#include <cmath>

namespace restaurant {

void RestaurantView::render(SimulationController& controller) {
    ImGui::Begin("Restaurant Floor Plan");

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();

    // Background
    drawList->AddRectFilled(
        canvasPos,
        ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
        IM_COL32(30, 30, 40, 255));

    float padding = 12.0f;
    float kitchenWidth = canvasSize.x * 0.22f;
    float leftWidth = canvasSize.x - kitchenWidth - padding * 3;
    float waitingHeight = 70.0f;  // Fixed height for waiting area
    float diningHeight = canvasSize.y - waitingHeight - padding * 3;

    // ─── Kitchen Area (right side, full height) ──────────────────
    float kx = canvasPos.x + leftWidth + padding * 2;
    float ky = canvasPos.y + padding;
    float kw = kitchenWidth;
    float kh = canvasSize.y - padding * 2;

    drawList->AddRectFilled(
        ImVec2(kx, ky), ImVec2(kx + kw, ky + kh),
        IM_COL32(50, 30, 30, 255));
    drawList->AddRect(
        ImVec2(kx, ky), ImVec2(kx + kw, ky + kh),
        IM_COL32(200, 100, 100, 255), 5.0f, 0, 2.0f);
    drawList->AddText(ImVec2(kx + 10, ky + 5),
                      IM_COL32(255, 150, 150, 255), "KITCHEN");

    // Draw chefs
    auto& chefs = controller.getKitchen().getChefs();
    for (int i = 0; i < static_cast<int>(chefs.size()); ++i) {
        float cy = ky + 30 + i * 50;
        ImU32 chefColor = chefs[i].isBusy ?
            IM_COL32(255, 100, 100, 255) : IM_COL32(100, 255, 100, 255);
        drawList->AddCircleFilled(
            ImVec2(kx + kw / 2, cy + 15), 12, chefColor);
        drawList->AddText(ImVec2(kx + 5, cy + 30),
                          IM_COL32(200, 200, 200, 255),
                          chefs[i].isBusy ? "Cooking..." : "Idle");
    }

    // ─── Dining Area (top-left) ──────────────────────────────────
    float dx = canvasPos.x + padding;
    float dy = canvasPos.y + padding;
    float dw = leftWidth;
    float dh = diningHeight;

    drawList->AddRectFilled(
        ImVec2(dx, dy), ImVec2(dx + dw, dy + dh),
        IM_COL32(35, 40, 50, 255));
    drawList->AddRect(
        ImVec2(dx, dy), ImVec2(dx + dw, dy + dh),
        IM_COL32(100, 150, 200, 255), 5.0f, 0, 2.0f);
    drawList->AddText(ImVec2(dx + 10, dy + 5),
                      IM_COL32(150, 200, 255, 255), "DINING AREA");

    // Draw tables in a grid
    int seats = controller.getConfig().seatingCapacity;
    int cols = std::max(1, static_cast<int>(std::ceil(std::sqrt(seats))));
    int rows = (seats + cols - 1) / cols;

    float tableW = std::min(60.0f, (dw - 40) / cols - 10);
    float tableH = std::min(40.0f, (dh - 40) / rows - 10);
    float gapX = (dw - 20) / cols;
    float gapY = (dh - 30) / rows;

    for (int i = 0; i < seats; ++i) {
        int col = i % cols;
        int row = i / cols;
        float tx = dx + 15 + col * gapX + (gapX - tableW) / 2;
        float ty = dy + 30 + row * gapY + (gapY - tableH) / 2;

        // Find customer at this seat
        bool occupied = false;
        CustomerState customerState = CustomerState::LEFT;
        int custId = -1;

        for (auto& c : controller.getCustomers()) {
            if (c->getSeatNumber() == i + 1 &&
                c->getState() != CustomerState::LEFT &&
                c->getState() != CustomerState::ARRIVING &&
                c->getState() != CustomerState::WAITING_FOR_SEAT) {
                occupied = true;
                customerState = c->getState();
                custId = c->getId();
                break;
            }
        }

        // Table
        ImU32 tableColor = occupied ?
            IM_COL32(80, 100, 120, 255) : IM_COL32(50, 60, 70, 255);
        drawList->AddRectFilled(
            ImVec2(tx, ty), ImVec2(tx + tableW, ty + tableH),
            tableColor, 5.0f);

        // Table number
        char tn[8];
        snprintf(tn, sizeof(tn), "T%d", i + 1);
        drawList->AddText(ImVec2(tx + 3, ty + 2),
                          IM_COL32(150, 150, 150, 200), tn);

        if (occupied) {
            auto sc = customerStateColor(customerState);
            ImU32 custColor = IM_COL32(
                (int)(sc.r * 255), (int)(sc.g * 255),
                (int)(sc.b * 255), 255);

            // Customer circle
            drawList->AddCircleFilled(
                ImVec2(tx + tableW / 2, ty + tableH / 2),
                10, custColor);

            // Customer ID
            char cid[8];
            snprintf(cid, sizeof(cid), "C%d", custId);
            drawList->AddText(
                ImVec2(tx + tableW / 2 - 7, ty + tableH / 2 - 5),
                IM_COL32(255, 255, 255, 255), cid);
        }
    }

    // ─── Waiting Area (bottom-left, proper box) ──────────────────
    float wx = canvasPos.x + padding;
    float wy = canvasPos.y + padding + diningHeight + padding;
    float ww = leftWidth;
    float wh = waitingHeight;

    // Waiting area box
    drawList->AddRectFilled(
        ImVec2(wx, wy), ImVec2(wx + ww, wy + wh),
        IM_COL32(40, 40, 30, 255));
    drawList->AddRect(
        ImVec2(wx, wy), ImVec2(wx + ww, wy + wh),
        IM_COL32(200, 200, 100, 255), 5.0f, 0, 2.0f);
    drawList->AddText(ImVec2(wx + 10, wy + 5),
                      IM_COL32(230, 230, 130, 255), "WAITING AREA");

    // Count and draw waiting customers
    float custX = wx + 15;
    float custY = wy + 28;
    int waitingCount = 0;

    for (auto& c : controller.getCustomers()) {
        if (c->getState() == CustomerState::ARRIVING ||
            c->getState() == CustomerState::WAITING_FOR_SEAT) {
            waitingCount++;
            auto sc = customerStateColor(c->getState());
            ImU32 color = IM_COL32(
                (int)(sc.r * 255), (int)(sc.g * 255),
                (int)(sc.b * 255), 255);

            drawList->AddCircleFilled(ImVec2(custX + 10, custY + 10), 10, color);

            char cid[8];
            snprintf(cid, sizeof(cid), "C%d", c->getId());
            drawList->AddText(ImVec2(custX + 3, custY + 3),
                              IM_COL32(255, 255, 255, 255), cid);
            custX += 30;

            // Wrap to next row if too many waiting
            if (custX > wx + ww - 30) {
                custX = wx + 15;
                custY += 25;
            }
        }
    }

    // Show count or "empty" message
    if (waitingCount == 0 && controller.isRunning()) {
        drawList->AddText(ImVec2(wx + 15, wy + 30),
                          IM_COL32(120, 120, 100, 255), "No customers waiting");
    }

    ImGui::End();
}

} // namespace restaurant
