#pragma once

#include <glm/glm.hpp>

#include <filesystem>
#include <string>
#include <vector>


namespace Levels
{

// ============================================================
// Scene object
// ============================================================

struct LevelObjectData
{
    std::string name;

    std::filesystem::path modelPath;


    glm::vec3 position{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 rotation{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 scale{
        1.0f,
        1.0f,
        1.0f
    };
};


// ============================================================
// Directional light / sun
// ============================================================

struct LevelSunData
{
    glm::vec3 direction{
        0.0f,
        0.0f,
        -1.0f
    };


    glm::vec3 color{
        1.0f,
        1.0f,
        1.0f
    };


    float intensity =
        1.0f;


    bool enabled =
        true;
};


// ============================================================
// Point light
// ============================================================

struct LevelPointLightData
{
    std::string name;


    glm::vec3 position{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 color{
        1.0f,
        1.0f,
        1.0f
    };


    float intensity =
        1.0f;


    float range =
        10.0f;


    float selectionRadius =
        1.0f;


    bool enabled =
        true;
};


// ============================================================
// Spot light
// ============================================================

struct LevelSpotLightData
{
    std::string name;


    glm::vec3 position{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 rotation{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 color{
        1.0f,
        1.0f,
        1.0f
    };


    float intensity =
        1.0f;


    float range =
        10.0f;


    float innerAngle =
        15.0f;


    float outerAngle =
        25.0f;


    float selectionRadius =
        1.0f;


    bool enabled =
        true;
};


// ============================================================
// Complete level data
// ============================================================

struct LevelData
{
    LevelSunData sun;


    std::vector<LevelObjectData>
        objects;


    std::vector<LevelPointLightData>
        pointLights;


    std::vector<LevelSpotLightData>
        spotLights;
};

}
