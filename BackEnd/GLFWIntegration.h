#pragma once

// Prevent GLFW from including the system OpenGL headers.
// GLAD provides the OpenGL declarations instead.
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace GLFWIntegration
{
    bool Init();

    void beginFrame();
    void endFrame();

    bool windowIsOpen();
    void forceCloseWindow();
    
    const GLFWvidmode* getMode();

    extern GLFWwindow* window;
}
