#include <glad/glad.h>
#include "ui_utils.h"
#include "game_constants.h"
#include "geometry_utils.h"
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <algorithm>
#include <cmath>

namespace UI {
    static unsigned int wheelVAO = 0;
    static unsigned int wheelVBO = 0;
    static int lastRenderedSpokes = 0;
    static bool showCheatMenu = false;
    static unsigned int* wheelVertexCount = nullptr;

    void SetWheelGeometry(unsigned int vao, unsigned int vbo) {
        wheelVAO = vao;
        wheelVBO = vbo;
        lastRenderedSpokes = numSpokes;
    }

    void SetWheelVertexCountPtr(unsigned int* ptr) {
        wheelVertexCount = ptr;
    }

    void UpdateWheelGeometry() {
        if (wheelVAO == 0 || wheelVBO == 0) return;
        if (lastRenderedSpokes == numSpokes) return; // no change needed

        // recreate spoke geometry
        std::vector<float> wheelVerts = createSpokes(numSpokes, SPOKE_LENGTH);
        
        // update VBO with new spoke data
        glBindVertexArray(wheelVAO);
        glBindBuffer(GL_ARRAY_BUFFER, wheelVBO);
        glBufferData(GL_ARRAY_BUFFER, wheelVerts.size() * sizeof(float), wheelVerts.data(), GL_STATIC_DRAW);
        
        // update vertex count
        if (wheelVertexCount != nullptr) {
            *wheelVertexCount = wheelVerts.size() / 2;
        }
        
        lastRenderedSpokes = numSpokes;
    }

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

        ImGui::Begin("Game Panel", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

        // game status
        ImGui::Separator();
        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "SCORE: %d", score);
        ImGui::Text("State: %s", gameState == AppState::MENU ? "Menu" : gameState == AppState::PLAYING ? "Playing" : "Game Over");
        ImGui::Text("Performance: %.1f FPS", ImGui::GetIO().Framerate);
        ImGui::Text("Round: %d / %d", get_current_round_display(), TOTAL_ROUNDS);
        ImGui::Text("Time Left: %.1fs", std::max(0.0f, ROUND_TIME - roundTimer));
        ImGui::Spacing();

        // toggle button for cheat menu
        ImGui::Separator();
        if (ImGui::Button(showCheatMenu ? "Hide Cheats" : "Show Cheats", ImVec2(-1.0f, 0.0f))) {
            showCheatMenu = !showCheatMenu;
        }
        ImGui::Spacing();

        if (showCheatMenu) {
            // GAMEPLAY CONTROLS
            ImGui::TextDisabled("GAMEPLAY CONTROLS");
            ImGui::Separator();
            ImGui::SliderFloat("Cannon X", &cannonX, 0.5f, WORLD_SIZE - 0.5f, "%.2f");
            ImGui::SliderFloat("Cannon Speed", &cannonSpeed, 1.0f, 10.0f, "%.1f");
            ImGui::SliderFloat("Wheel RPM", &currentRPM, 5.0f, 120.0f, "%.1f");
            
            int prevSpokes = numSpokes;
            ImGui::SliderInt("Wheel Spokes", &numSpokes, 3, 6);
            if (numSpokes != prevSpokes) {
                UpdateWheelGeometry();
            }
            ImGui::Spacing();

            // BALL CONTROLS
            ImGui::TextDisabled("BALL CHEAT");
            ImGui::Separator();
            ImGui::SliderFloat("Ball X", &ballX, 0.0f, WORLD_SIZE, "%.2f");
            ImGui::SliderFloat("Ball Y", &ballY, 0.0f, WORLD_SIZE, "%.2f");
            ImGui::Checkbox("Ball Active##cheat", &ballActive);
            ImGui::Spacing();

            // WHEEL & BIRD POSITION
            ImGui::TextDisabled("OBJECT POSITIONS");
            ImGui::Separator();
            ImGui::SliderFloat("Wheel Angle", &wheelAngle, 0.0f, static_cast<float>(2.0*M_PI), "%.1f");
            ImGui::SliderFloat("Wheel Y", &wheelY, 1.0f, WORLD_SIZE - 1.0f, "%.2f");
            ImGui::SliderFloat("Bird Y", &birdY, 1.0f, WORLD_SIZE - 1.0f, "%.2f");
            ImGui::SliderFloat("Target X", &targetX, 0.0f, WORLD_SIZE, "%.2f");
            ImGui::Spacing();
        }

        // ACTION BUTTONS
        ImGui::TextDisabled("ACTIONS");
        ImGui::Separator();
        const bool disableActionButtons = (gameState != AppState::PLAYING);
        if (disableActionButtons) {
            ImGui::BeginDisabled();
        }
        if (ImGui::Button("Fire", ImVec2(-1.0f, 0.0f))) {
            fire_ball();
        }
        if (ImGui::Button("Skip Round", ImVec2(-1.0f, 0.0f))) {
            start_next_round();
        }
        if (disableActionButtons) {
            ImGui::EndDisabled();
        }

        if (ImGui::Button(gameState == AppState::MENU ? "Start Game" : "Restart Game", ImVec2(-1.0f, 0.0f))) {
            start_game();
        }
        if (ImGui::Button("Main Menu", ImVec2(-1.0f, 0.0f))) {
            return_to_menu();
        }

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