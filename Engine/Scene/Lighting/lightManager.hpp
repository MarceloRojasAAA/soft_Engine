#pragma once

#include "directionalLight.hpp"

#include <glm/glm.hpp>


class Scene;
class Shader;


class LightManager
{
public:

    static constexpr int MaxPointLights =
        16;


    static constexpr int MaxSpotLights =
        16;


    DirectionalLight sun;


    glm::vec3 ambientColor{
        0.25f
    };


    void Apply(
        Shader& shader,
        const Scene& scene
    ) const;
};