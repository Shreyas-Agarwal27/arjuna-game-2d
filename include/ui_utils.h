#ifndef UI_UTILS_H
#define UI_UTILS_H


#include <GLFW/glfw3.h>
#include "game_state.h"

namespace UI {
    // lifecycle functions
    void Init(GLFWwindow* window);
    void NewFrame();
    void RenderDrawData();
    void Cleanup();
    bool WantsMouseCapture();
    bool WantsKeyboardCapture();

    // Specific UI panels
    void RenderDashboard();
    void RenderStartEndScreens();
    
    // Aesthetics
    void ApplyModernTheme();
    
    // wheel geometry update
    void SetWheelGeometry(unsigned int vao, unsigned int vbo);
    void SetWheelVertexCountPtr(unsigned int* ptr);
    void UpdateWheelGeometry();
}

#endif

