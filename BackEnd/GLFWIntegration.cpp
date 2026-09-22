#include "GLFWIntegration.h"
#include "../Engine/Viewport/viewport.h"

#include <iostream>

namespace GLFWIntegration
{
    GLFWwindow* window = nullptr;
    
    namespace
    {
        bool forceCloseRequested = false;
    }

    bool Init()
    {
        glfwInit();
//Once you add VULKAN put this into an IF statement if OPENGL is being used.
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//Naked window
        glfwWindowHint(GLFW_DECORATED,GLFW_FALSE);
        
        const GLFWvidmode* mode = getMode();
        int height = mode->height;
        int width = mode->width;
        
        window = glfwCreateWindow(width, height, "DCW", nullptr, nullptr);

        if (window == nullptr)
        {
            std::cerr << "Failed to create GLFW window." << std::endl;
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(window);
//Passes framebuffer size from GLFW to viewport...
	    glfwSetFramebufferSizeCallback(window, Viewport::get_framebuffer_size);

        return true;
    }

    void beginFrame()
    {
        glfwPollEvents();
    }

    void endFrame()
    {
        if (window != nullptr)
        {
            glfwSwapBuffers(window);
        }
    }

    bool windowIsOpen()
    {
        if (window == nullptr)
        {
            return false;
        }

        return
            glfwWindowShouldClose(window) == GLFW_FALSE &&
            !forceCloseRequested;
    }

    void forceCloseWindow()
    {
        forceCloseRequested = true;
    }
    
//This is for getting the videomode returning the size of the monitor

    const GLFWvidmode* getMode()
    {
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        if (monitor == nullptr) {
            return nullptr;
        }
        
        return glfwGetVideoMode(monitor);
    }
}
