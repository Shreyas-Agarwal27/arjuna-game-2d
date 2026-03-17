#include "ui_utils.h"
#include "game_constants.h"
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <algorithm>

namespace UI {

    void Init(GLFWwindow* window) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        
        // prevent disk io (imgui.ini)
        io.IniFilename = nullptr;

        // Setup Platform/Renderer backends
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330 core");

        ApplyModernTheme();
    }

    void NewFrame() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void RenderDrawData() {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void Cleanup() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    bool WantsMouseCapture() {
        return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
    }

    bool WantsKeyboardCapture() {
        return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
    }

    void RenderDashboard() {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        const ImVec2 panelSize(320.0f, 0.0f);
        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + viewport->WorkSize.x - panelSize.x - 12.0f, viewport->WorkPos.y + 12.0f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(panelSize, ImGuiCond_Always);

        ImGui::Begin("Game Dashboard", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

        ImGui::Separator();
        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "SCORE: %d", score);
        ImGui::Text("State: %s", gameState == AppState::MENU ? "Menu" : gameState == AppState::PLAYING ? "Playing" : "Game Over");
        ImGui::Text("Round: %d / %d", get_current_round_display(), TOTAL_ROUNDS);
        ImGui::Text("Time Left: %.1fs", std::max(0.0f, ROUND_TIME - roundTimer));
        ImGui::Spacing();

        ImGui::End();
    }

    void RenderStartEndScreens() {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        const ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove;

        if (gameState == AppState::MENU) {
            ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(ImVec2(420.0f, 280.0f), ImGuiCond_Always);
            ImGui::Begin("Start Menu", nullptr, flags);
            
            ImGui::SetWindowFontScale(2.5f);
            ImGui::SetCursorPos(ImVec2(30, 50));
            ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.4f, 1.0f), "Draupadi-svayamvara");
            
            ImGui::SetWindowFontScale(1.2f);
            ImGui::SetCursorPos(ImVec2(100, 120));
            ImGui::Text("Shoot through the wheel!");

            ImGui::SetCursorPos(ImVec2(100, 200));
            if (ImGui::Button("START GAME", ImVec2(200, 60))) {
                start_game();
            }
            ImGui::End();
        }
        else if (gameState == AppState::GAMEOVER) {
            ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(ImVec2(400.0f, 280.0f), ImGuiCond_Always);
            ImGui::Begin("Game Over", nullptr, flags);
            
            ImGui::SetWindowFontScale(3.0f);
            ImGui::SetCursorPos(ImVec2(90, 40));
            ImGui::TextColored(ImVec4(0.9f, 0.2f, 0.2f, 1.0f), "GAME OVER");
            
            ImGui::SetWindowFontScale(1.8f);
            ImGui::SetCursorPos(ImVec2(120, 110));
            ImGui::Text("Final Score: %d", score);

            ImGui::SetWindowFontScale(1.2f);
            ImGui::SetCursorPos(ImVec2(100, 200));
            if (ImGui::Button("PLAY AGAIN", ImVec2(200, 60))) {
                start_game();
            }
            ImGui::End();
        }
    }

    void ApplyModernTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 8.0f;
        style.FrameRounding = 4.0f;
        style.GrabRounding = 4.0f;
        style.PopupRounding = 4.0f;
        style.ScrollbarRounding = 8.0f;
        
        style.WindowPadding = ImVec2(12, 12);
        style.ItemSpacing = ImVec2(8, 6);

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.06f, 0.06f, 0.06f, 0.94f);
        colors[ImGuiCol_TitleBg]        = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
        colors[ImGuiCol_TitleBgActive]  = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
        colors[ImGuiCol_FrameBg]        = ImVec4(0.20f, 0.21f, 0.22f, 0.54f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.40f);
        colors[ImGuiCol_FrameBgActive]  = ImVec4(0.28f, 0.28f, 0.28f, 0.67f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.26f, 0.98f, 0.35f, 1.00f);
        colors[ImGuiCol_SliderGrab]     = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
        colors[ImGuiCol_SliderGrabActive]=ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.20f, 0.25f, 0.29f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.28f, 0.56f, 1.00f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    }
}