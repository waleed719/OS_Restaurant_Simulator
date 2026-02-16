/**
 * @file main.cpp
 * @brief Entry point for the Multi-Process Restaurant Simulator.
 *
 * Sets up GLFW + OpenGL3 window, initializes ImGui with a dark theme,
 * and runs the main render loop. Uses MVC architecture with ImGui views.
 *
 * @author Waleed Qamar
 * @date 2026
 */

#include "controller/SimulationController.h"
#include "view/MainView.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>
#include <cstdio>

static void glfwErrorCallback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

/**
 * @brief Configure ImGui with a premium dark theme.
 */
static void setupTheme() {
    ImGuiStyle& style = ImGui::GetStyle();

    // Rounding
    style.WindowRounding    = 6.0f;
    style.ChildRounding     = 4.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.GrabRounding      = 3.0f;
    style.TabRounding       = 4.0f;

    // Spacing
    style.WindowPadding     = ImVec2(10, 10);
    style.FramePadding      = ImVec2(8, 4);
    style.ItemSpacing       = ImVec2(8, 6);
    style.ItemInnerSpacing  = ImVec2(6, 4);

    // Colors — dark slate blue theme
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]           = ImVec4(0.10f, 0.10f, 0.14f, 1.00f);
    colors[ImGuiCol_ChildBg]            = ImVec4(0.08f, 0.08f, 0.12f, 1.00f);
    colors[ImGuiCol_PopupBg]            = ImVec4(0.12f, 0.12f, 0.16f, 0.94f);
    colors[ImGuiCol_Border]             = ImVec4(0.25f, 0.25f, 0.35f, 0.50f);
    colors[ImGuiCol_FrameBg]            = ImVec4(0.15f, 0.15f, 0.22f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.22f, 0.22f, 0.32f, 1.00f);
    colors[ImGuiCol_FrameBgActive]      = ImVec4(0.28f, 0.28f, 0.40f, 1.00f);
    colors[ImGuiCol_TitleBg]            = ImVec4(0.08f, 0.08f, 0.12f, 1.00f);
    colors[ImGuiCol_TitleBgActive]      = ImVec4(0.14f, 0.14f, 0.22f, 1.00f);
    colors[ImGuiCol_MenuBarBg]          = ImVec4(0.12f, 0.12f, 0.16f, 1.00f);
    colors[ImGuiCol_ScrollbarBg]        = ImVec4(0.08f, 0.08f, 0.12f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab]      = ImVec4(0.25f, 0.25f, 0.35f, 1.00f);
    colors[ImGuiCol_CheckMark]          = ImVec4(0.40f, 0.75f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrab]         = ImVec4(0.35f, 0.55f, 0.85f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]   = ImVec4(0.45f, 0.65f, 0.95f, 1.00f);
    colors[ImGuiCol_Button]             = ImVec4(0.20f, 0.30f, 0.50f, 1.00f);
    colors[ImGuiCol_ButtonHovered]      = ImVec4(0.28f, 0.40f, 0.62f, 1.00f);
    colors[ImGuiCol_ButtonActive]       = ImVec4(0.35f, 0.50f, 0.75f, 1.00f);
    colors[ImGuiCol_Header]             = ImVec4(0.18f, 0.22f, 0.35f, 1.00f);
    colors[ImGuiCol_HeaderHovered]      = ImVec4(0.25f, 0.30f, 0.45f, 1.00f);
    colors[ImGuiCol_HeaderActive]       = ImVec4(0.30f, 0.38f, 0.55f, 1.00f);
    colors[ImGuiCol_Separator]          = ImVec4(0.22f, 0.22f, 0.32f, 1.00f);
    colors[ImGuiCol_Tab]                = ImVec4(0.14f, 0.16f, 0.24f, 1.00f);
    colors[ImGuiCol_TabHovered]         = ImVec4(0.28f, 0.35f, 0.52f, 1.00f);
    colors[ImGuiCol_TabSelected]        = ImVec4(0.22f, 0.28f, 0.42f, 1.00f);

    colors[ImGuiCol_TableHeaderBg]      = ImVec4(0.14f, 0.16f, 0.24f, 1.00f);
    colors[ImGuiCol_TableBorderStrong]  = ImVec4(0.22f, 0.22f, 0.32f, 1.00f);
    colors[ImGuiCol_TableBorderLight]   = ImVec4(0.18f, 0.18f, 0.26f, 1.00f);
    colors[ImGuiCol_TableRowBg]         = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_TableRowBgAlt]      = ImVec4(1.00f, 1.00f, 1.00f, 0.03f);
    colors[ImGuiCol_TextSelectedBg]     = ImVec4(0.30f, 0.50f, 0.80f, 0.35f);
    colors[ImGuiCol_PlotHistogram]      = ImVec4(0.35f, 0.65f, 1.00f, 1.00f);
}

int main(int, char**) {
    // Setup GLFW
    glfwSetErrorCallback(glfwErrorCallback);
    if (!glfwInit()) return 1;

    // OpenGL 3.3
    const char* glslVersion = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        1400, 900,
        "Multi-Process Restaurant Simulator — OS Lab Project",
        nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // VSync

    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Setup theme
    setupTheme();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glslVersion);

    // Create MVC controller and view
    restaurant::SimulationController controller;
    restaurant::MainView mainView(controller);

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Render all views
        mainView.render();

        // Rendering
        ImGui::Render();
        int displayW, displayH;
        glfwGetFramebufferSize(window, &displayW, &displayH);
        glViewport(0, 0, displayW, displayH);
        glClearColor(0.06f, 0.06f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    controller.stop();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
