#pragma once

#include "OpenGL/GL_shader.h"

#include "Engine/Console/console.hpp"

#include "Engine/Scene/Camera/camera.hpp"
#include "Engine/Scene/Lighting/lightManager.hpp"
#include "Engine/Scene/scene.hpp"

#include <string>


class Engine
{
public:

    Engine();


    bool Init();


    void Update();


    void Draw();


    void Shutdown();


    Scene& GetScene();


    LightManager& GetLightManager();


    Camera& GetCamera();


private:

    // ========================================================
    // Console commands
    // ========================================================

    void ProcessConsoleCommands();


    void ProcessCommand(
        const std::string& command
    );


    // ========================================================
    // Runtime systems
    // ========================================================

    Console console;


    Shader shader;


    Camera camera;


    Scene scene;


    LightManager lightManager;


    // ========================================================
    // Temporary window state
    //
    // GLFW dependency will be abstracted later.
    // ========================================================

    int windowWidth =
        0;


    int windowHeight =
        0;


    bool initialized =
        false;
};
