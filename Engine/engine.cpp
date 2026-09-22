#include "engine.hpp"

#include "BackEnd/GLFWIntegration.h"

#include "Engine/Editor/DebugDraw/debugRenderer.hpp"
#include "Engine/Editor/Gizmo/gizmo.hpp"
#include "Engine/Editor/Selection/mousePicking.hpp"

#include "Engine/Scene/Levels/levelLoader.hpp"

#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>
#include <string>


// ============================================================
// Constructor
//
// TEMPORARY:
//
// Camera currently requires GLFWwindow*.
//
// Later this should be replaced with a higher-level window /
// input abstraction.
// ============================================================

Engine::Engine()
    : camera(
        GLFWIntegration::window
    )
{
}


// ============================================================
// Init
// ============================================================

bool Engine::Init()
{
    // ========================================================
    // Debug renderer
    // ========================================================

    if (
        !DebugRenderer::Init()
    )
    {
        return false;
    }


    // ========================================================
    // Main shader
    // ========================================================

    shader.use(
        "shader"
    );


    shader.setInt(
        "texture_basecolor",
        0
    );


    shader.setInt(
        "texture_ao",
        1
    );


    shader.setInt(
        "texture_metallic",
        2
    );


    shader.setInt(
        "texture_normal",
        3
    );


    shader.setInt(
        "texture_roughness",
        4
    );


    // ========================================================
    // Window dimensions
    //
    // TEMPORARY GLFW dependency.
    // ========================================================

    glfwGetWindowSize(
        GLFWIntegration::window,
        &windowWidth,
        &windowHeight
    );


    // ========================================================
    // Console
    //
    // Starts the terminal input thread.
    // ========================================================

    console.Start();


    initialized =
        true;


    std::cout
        << "[Engine] Initialized.\n";


    std::cout
        << "[Console] Ready for commands.\n";


    return true;
}


// ============================================================
// Update
// ============================================================

void Engine::Update()
{
    if (
        !initialized
    )
    {
        return;
    }


    // ========================================================
    // Console
    //
    // Commands are collected on the console thread but are
    // executed here on the main engine thread.
    // ========================================================

    ProcessConsoleCommands();


    // ========================================================
    // Window dimensions
    //
    // TEMPORARY GLFW dependency.
    // ========================================================

    glfwGetWindowSize(
        GLFWIntegration::window,
        &windowWidth,
        &windowHeight
    );


    // ========================================================
    // Camera
    // ========================================================

    camera.Update();


    // ========================================================
    // Mouse picking
    // ========================================================

    MousePicking::Update(
        GLFWIntegration::window,
        camera,
        scene
    );
}


// ============================================================
// Draw
// ============================================================

void Engine::Draw()
{
    if (
        !initialized
    )
    {
        return;
    }


    // ========================================================
    // Main shader
    // ========================================================

    shader.use(
        "shader"
    );


    // ========================================================
    // Camera
    // ========================================================

    camera.Apply(
        shader
    );


    // ========================================================
    // Lighting
    // ========================================================

    lightManager.Apply(
        shader,
        scene
    );


    // ========================================================
    // Scene
    // ========================================================

    scene.Draw(
        shader
    );


    // ========================================================
    // Debug light markers
    // ========================================================

    for (
        const auto& light :
        scene.GetLights()
    )
    {
        DebugRenderer::DrawSphere(
            light->transform.GetPosition(),
            0.25f,
            light->color,
            camera.GetViewMatrix(),
            camera.GetProjectionMatrix()
        );
    }


    // ========================================================
    // Gizmo
    // ========================================================

    Gizmo::Draw(
        camera,
        0.0f,
        0.0f,
        static_cast<float>(
            windowWidth
        ),
        static_cast<float>(
            windowHeight
        )
    );
}


// ============================================================
// Process console commands
// ============================================================

void Engine::ProcessConsoleCommands()
{
    while (
        console.HasCommand()
    )
    {
        const std::string command =
            console.PopCommand();


        ProcessCommand(
            command
        );
    }
}


// ============================================================
// Process command
// ============================================================

void Engine::ProcessCommand(
    const std::string& command
)
{
    std::istringstream stream(
        command
    );


    std::string commandName;


    stream >>
        commandName;


    // ========================================================
    // Empty command
    // ========================================================

    if (
        commandName.empty()
    )
    {
        return;
    }


    // ========================================================
    // loadlevel
    //
    // Example:
    //
    // loadlevel sponza
    // ========================================================

    if (
        commandName ==
        "loadlevel"
    )
    {
        std::string levelName;


        stream >>
            levelName;


        if (
            levelName.empty()
        )
        {
            std::cout
                << "[Console] Usage: loadlevel <level>\n";


            return;
        }


        const std::string levelPath =
            "../src/Engine/Scene/Levels/levels/" +
            levelName +
            ".json";


        std::cout
            << "[Console] Loading level: "
            << levelName
            << '\n';


        if (
            !Levels::LevelLoader::Load(
                levelPath,
                scene,
                lightManager
            )
        )
        {
            std::cout
                << "[Console] Failed to load level: "
                << levelName
                << '\n';


            return;
        }


        std::cout
            << "[Console] Level loaded: "
            << levelName
            << '\n';


        return;
    }


    // ========================================================
    // help
    // ========================================================

    if (
        commandName ==
        "help"
    )
    {
        std::cout
            << "\nAvailable commands:\n"
            << "  loadlevel <name>\n"
            << "  help\n"
            << '\n';


        return;
    }


    // ========================================================
    // Unknown command
    // ========================================================

    std::cout
        << "[Console] Unknown command: "
        << commandName
        << '\n';
}


// ============================================================
// Shutdown
// ============================================================

void Engine::Shutdown()
{
    if (
        !initialized
    )
    {
        return;
    }


    // ========================================================
    // Console
    // ========================================================

    console.Stop();


    // ========================================================
    // Debug renderer
    // ========================================================

    DebugRenderer::Shutdown();


    initialized =
        false;


    std::cout
        << "[Engine] Shutdown.\n";
}


// ============================================================
// Get scene
// ============================================================

Scene& Engine::GetScene()
{
    return scene;
}


// ============================================================
// Get light manager
// ============================================================

LightManager&
Engine::GetLightManager()
{
    return lightManager;
}


// ============================================================
// Get camera
// ============================================================

Camera& Engine::GetCamera()
{
    return camera;
}
