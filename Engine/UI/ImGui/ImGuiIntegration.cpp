#include "ImGuiIntegration.h"

#include <iostream>

#include <glad/glad.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <ImGuizmo.h>


namespace ImGuiIntegration
{

    namespace
    {

        bool initialized = false;
        bool showDemoWindow = true;

        float testValue = 0.5f;
        bool wireframeEnabled = false;

    }


    bool Init(
        GLFWwindow* window
    )
    {
        if (
            initialized
        )
        {
            return true;
        }


        if (
            window == nullptr
        )
        {
            std::cerr
                << "ImGui initialization failed: GLFW window is null.\n";

            return false;
        }


        IMGUI_CHECKVERSION();

        ImGui::CreateContext();


        ImGuiIO& io =
            ImGui::GetIO();

        io.ConfigFlags |=
            ImGuiConfigFlags_NavEnableKeyboard;


        ImGui::StyleColorsDark();


        if (
            !ImGui_ImplGlfw_InitForOpenGL(
                window,
                true
            )
        )
        {
            std::cerr
                << "ImGui GLFW backend initialization failed.\n";

            ImGui::DestroyContext();

            return false;
        }


        if (
            !ImGui_ImplOpenGL3_Init(
                "#version 330 core"
            )
        )
        {
            std::cerr
                << "ImGui OpenGL backend initialization failed.\n";

            ImGui_ImplGlfw_Shutdown();
            ImGui::DestroyContext();

            return false;
        }


        initialized = true;


        std::cout
            << "ImGui initialized successfully.\n";


        return true;
    }


    void BeginFrame()
    {
        if (
            !initialized
        )
        {
            return;
        }


        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();

        ImGui::NewFrame();

        ImGuizmo::BeginFrame();
    }


    void Draw()
    {
        if (
            !initialized
        )
        {
            return;
        }


        if (
            showDemoWindow
        )
        {
            ImGui::ShowDemoWindow(
                &showDemoWindow
            );
        }


        ImGui::Begin(
            "Soft Engine"
        );


        ImGui::Text(
            "Dear ImGui is working."
        );


        ImGui::Separator();


        ImGui::SliderFloat(
            "Test value",
            &testValue,
            0.0f,
            1.0f
        );


        if (
            ImGui::Checkbox(
                "Wireframe",
                &wireframeEnabled
            )
        )
        {
            if (
                wireframeEnabled
            )
            {
                glPolygonMode(
                    GL_FRONT_AND_BACK,
                    GL_LINE
                );
            }
            else
            {
                glPolygonMode(
                    GL_FRONT_AND_BACK,
                    GL_FILL
                );
            }
        }


        ImGui::Checkbox(
            "Show ImGui demo window",
            &showDemoWindow
        );


        ImGui::Text(
            "Frame time: %.3f ms",
            1000.0f /
            ImGui::GetIO().Framerate
        );


        ImGui::Text(
            "FPS: %.1f",
            ImGui::GetIO().Framerate
        );


        ImGui::End();
    }


    void EndFrame()
    {
        if (
            !initialized
        )
        {
            return;
        }


        ImGui::Render();


        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );
    }


    void Shutdown()
    {
        if (
            !initialized
        )
        {
            return;
        }


        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();

        ImGui::DestroyContext();


        initialized = false;


        std::cout
            << "ImGui shut down successfully.\n";
    }

}
