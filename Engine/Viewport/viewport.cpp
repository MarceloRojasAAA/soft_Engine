#include "viewport.h"

#include <iostream>

namespace Viewport
{
    void get_framebuffer_size(GLFWwindow* window, int width, int height) {
    
    //change this to an if once we start using vulkan
    OpenGLViewport::Init(width, height);
    
    }
}
