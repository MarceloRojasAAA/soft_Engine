#include "backEnd.h"

#include "GLFWIntegration.h"

#include "../Engine/Viewport/viewport.h"

#include "../OpenGL/GL_backEnd.h"
#include "../OpenGL/GL_viewport.h"
#include "../Engine/UI/ImGui/ImGuiIntegration.h"

#include <iostream>

namespace BackEnd
{
    bool Init()
    {
        // Initialize GLFW and create the window/context first.
        if (!GLFWIntegration::Init())
        {
            std::cerr
                << "GLFW integration initialization failed."
                << std::endl;
            return false;
        }

        // GLAD requires an active OpenGL context.
        if (!OpenGLBackEnd::Init())
        {
            std::cerr
                << "OpenGL backend initialization failed."
                << std::endl;
            return false;
        }

	if (!ImGuiIntegration::Init(GLFWIntegration::window)) {
    std::cerr
        << "ImGui initialization failed."
        << std::endl;

    return false;
    }
        return true;
    }

    void beginFrame()
    {
        // GLFW handles window events and input events.
        GLFWIntegration::beginFrame();
        // OpenGL handles clearing its framebuffer.
        OpenGLBackEnd::beginFrame();

        ImGuiIntegration::BeginFrame();
    }

    void endFrame()
    {
	ImGuiIntegration::Draw();
        ImGuiIntegration::EndFrame();

        GLFWIntegration::endFrame();
    }

    bool windowIsOpen()
    {
        return GLFWIntegration::windowIsOpen();
    }

    void forceCloseWindow()
    {
        GLFWIntegration::forceCloseWindow();
    }
}
