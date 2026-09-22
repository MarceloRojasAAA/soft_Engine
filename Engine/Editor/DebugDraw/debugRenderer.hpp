#pragma once

#include <glm/glm.hpp>

namespace DebugRenderer
{
    // Call once after OpenGL/GLAD has been initialized.
    bool Init();

    // Call once when shutting down the engine.
    void Shutdown();

    // Draws a wireframe sphere.
    //
    // view and projection should come from your camera.
    void DrawSphere(
        const glm::vec3& position,
        float radius,
        const glm::vec3& color,
        const glm::mat4& view,
        const glm::mat4& projection
    );
}
