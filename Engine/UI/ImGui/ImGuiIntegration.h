#pragma once

struct GLFWwindow;

namespace ImGuiIntegration
{
    bool Init(GLFWwindow* window);

    void BeginFrame();
    void Draw();
    void EndFrame();

    void Shutdown();
}
