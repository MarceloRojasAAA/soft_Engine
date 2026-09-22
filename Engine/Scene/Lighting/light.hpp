#pragma once

#include "../Transform/transform.hpp" // Adjust path for your engine

#include <glm/glm.hpp>

#include <cstdint>
#include <string>


using LightID = std::uint64_t;


enum class LightType
{
    Point,
    Spot,
    Directional,
    Area
};


struct Light
{
    virtual ~Light() = default;

    LightID id = 0;

    std::string name = "Light";

    LightType type = LightType::Point;

    Transform transform;

    glm::vec3 color{ 1.0f };

    float intensity = 1.0f;

    bool enabled = true;

    // Size of the editor-only picking sphere
    float selectionRadius = 0.35f;
};