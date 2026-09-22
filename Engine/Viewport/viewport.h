#pragma once

// Prevent GLFW from including the system OpenGL headers.
// GLAD provides the OpenGL declarations instead.
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "../../OpenGL/GL_viewport.h"

namespace Viewport
{
    void get_framebuffer_size(GLFWwindow* window, int width, int height);
}
