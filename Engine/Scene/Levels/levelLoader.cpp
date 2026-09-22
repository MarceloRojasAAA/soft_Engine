#include "levelLoader.hpp"

#include "levelData.hpp"

#include "AssetManager/assetManager.h"

#include "Engine/Scene/scene.hpp"
#include "Engine/Scene/SceneObject/sceneObject.hpp"

#include "Engine/Scene/Lighting/lightManager.hpp"
#include "Engine/Scene/Lighting/pointLight.hpp"
#include "Engine/Scene/Lighting/spotLight.hpp"

#include <nlohmann/json.hpp>

#include <glm/glm.hpp>

#include <fstream>
#include <iostream>
#include <string>


namespace Levels
{

namespace
{

// ============================================================
// Read vec3
//
// Converts:
//
// [1.0, 2.0, 3.0]
//
// into:
//
// glm::vec3(1.0f, 2.0f, 3.0f)
// ============================================================

glm::vec3 ReadVec3(
    const nlohmann::json& json,
    const glm::vec3& defaultValue
)
{
    if (
        !json.is_array() ||
        json.size() != 3
    )
    {
        return defaultValue;
    }


    return glm::vec3(
        json[0].get<float>(),
        json[1].get<float>(),
        json[2].get<float>()
    );
}


// ============================================================
// Parse level JSON
// ============================================================

bool ParseLevelData(
    const nlohmann::json& json,
    LevelData& levelData
)
{
    // ========================================================
    // Sun
    // ========================================================

    if (
        json.contains("sun") &&
        json["sun"].is_object()
    )
    {
        const auto& sun =
            json["sun"];


        if (
            sun.contains("direction")
        )
        {
            levelData.sun.direction =
                ReadVec3(
                    sun["direction"],
                    levelData.sun.direction
                );
        }


        if (
            sun.contains("color")
        )
        {
            levelData.sun.color =
                ReadVec3(
                    sun["color"],
                    levelData.sun.color
                );
        }


        levelData.sun.intensity =
            sun.value(
                "intensity",
                levelData.sun.intensity
            );


        levelData.sun.enabled =
            sun.value(
                "enabled",
                levelData.sun.enabled
            );
    }


    // ========================================================
    // Scene objects
    // ========================================================

    if (
        json.contains("objects") &&
        json["objects"].is_array()
    )
    {
        for (
            const auto& objectJson :
            json["objects"]
        )
        {
            LevelObjectData objectData;


            objectData.name =
                objectJson.value(
                    "name",
                    std::string{}
                );


            objectData.modelPath =
                objectJson.value(
                    "model",
                    std::string{}
                );


            if (
                objectJson.contains("position")
            )
            {
                objectData.position =
                    ReadVec3(
                        objectJson["position"],
                        objectData.position
                    );
            }


            if (
                objectJson.contains("rotation")
            )
            {
                objectData.rotation =
                    ReadVec3(
                        objectJson["rotation"],
                        objectData.rotation
                    );
            }


            if (
                objectJson.contains("scale")
            )
            {
                objectData.scale =
                    ReadVec3(
                        objectJson["scale"],
                        objectData.scale
                    );
            }


            if (
                objectData.modelPath.empty()
            )
            {
                std::cerr
                    << "[LevelLoader] Object \""
                    << objectData.name
                    << "\" has no model path.\n";

                continue;
            }


            levelData.objects.push_back(
                objectData
            );
        }
    }


    // ========================================================
    // Point lights
    // ========================================================

    if (
        json.contains("pointLights") &&
        json["pointLights"].is_array()
    )
    {
        for (
            const auto& lightJson :
            json["pointLights"]
        )
        {
            LevelPointLightData lightData;


            lightData.name =
                lightJson.value(
                    "name",
                    std::string{
                        "Point Light"
                    }
                );


            if (
                lightJson.contains("position")
            )
            {
                lightData.position =
                    ReadVec3(
                        lightJson["position"],
                        lightData.position
                    );
            }


            if (
                lightJson.contains("color")
            )
            {
                lightData.color =
                    ReadVec3(
                        lightJson["color"],
                        lightData.color
                    );
            }


            lightData.intensity =
                lightJson.value(
                    "intensity",
                    lightData.intensity
                );


            lightData.range =
                lightJson.value(
                    "range",
                    lightData.range
                );


            lightData.selectionRadius =
                lightJson.value(
                    "selectionRadius",
                    lightData.selectionRadius
                );


            lightData.enabled =
                lightJson.value(
                    "enabled",
                    lightData.enabled
                );


            levelData.pointLights.push_back(
                lightData
            );
        }
    }


    // ========================================================
    // Spot lights
    // ========================================================

    if (
        json.contains("spotLights") &&
        json["spotLights"].is_array()
    )
    {
        for (
            const auto& lightJson :
            json["spotLights"]
        )
        {
            LevelSpotLightData lightData;


            lightData.name =
                lightJson.value(
                    "name",
                    std::string{
                        "Spot Light"
                    }
                );


            if (
                lightJson.contains("position")
            )
            {
                lightData.position =
                    ReadVec3(
                        lightJson["position"],
                        lightData.position
                    );
            }


            if (
                lightJson.contains("rotation")
            )
            {
                lightData.rotation =
                    ReadVec3(
                        lightJson["rotation"],
                        lightData.rotation
                    );
            }


            if (
                lightJson.contains("color")
            )
            {
                lightData.color =
                    ReadVec3(
                        lightJson["color"],
                        lightData.color
                    );
            }


            lightData.intensity =
                lightJson.value(
                    "intensity",
                    lightData.intensity
                );


            lightData.range =
                lightJson.value(
                    "range",
                    lightData.range
                );


            lightData.innerAngle =
                lightJson.value(
                    "innerAngle",
                    lightData.innerAngle
                );


            lightData.outerAngle =
                lightJson.value(
                    "outerAngle",
                    lightData.outerAngle
                );


            lightData.selectionRadius =
                lightJson.value(
                    "selectionRadius",
                    lightData.selectionRadius
                );


            lightData.enabled =
                lightJson.value(
                    "enabled",
                    lightData.enabled
                );


            levelData.spotLights.push_back(
                lightData
            );
        }
    }


    return true;
}


// ============================================================
// Build runtime level
// ============================================================

void BuildLevel(
    const LevelData& levelData,
    Scene& scene,
    LightManager& lightManager
)
{
    // ========================================================
    // Sun
    // ========================================================

    lightManager.sun.direction =
        levelData.sun.direction;


    lightManager.sun.color =
        levelData.sun.color;


    lightManager.sun.intensity =
        levelData.sun.intensity;


    lightManager.sun.enabled =
        levelData.sun.enabled;


    // ========================================================
    // Scene objects
    //
    // AssetManager owns the Model.
    //
    // SceneObject only keeps a non-owning Model*.
    // ========================================================

    for (
        const LevelObjectData& objectData :
        levelData.objects
    )
    {
        Model& model =
            AssetManager::LoadModel(
                objectData.modelPath.string()
            );


        SceneObject& object =
            scene.CreateObject(
                model
            );


        object.GetTransform().SetPosition(
            objectData.position
        );


        object.GetTransform().SetRotation(
            objectData.rotation
        );


        object.GetTransform().SetScale(
            objectData.scale
        );
    }


    // ========================================================
    // Point lights
    // ========================================================

    for (
        const LevelPointLightData& lightData :
        levelData.pointLights
    )
    {
        PointLight& light =
            scene.CreatePointLight();


        light.name =
            lightData.name;


        light.transform.SetPosition(
            lightData.position
        );


        light.color =
            lightData.color;


        light.intensity =
            lightData.intensity;


        light.range =
            lightData.range;


        light.selectionRadius =
            lightData.selectionRadius;


        light.enabled =
            lightData.enabled;
    }


    // ========================================================
    // Spot lights
    // ========================================================

    for (
        const LevelSpotLightData& lightData :
        levelData.spotLights
    )
    {
        SpotLight& light =
            scene.CreateSpotLight();


        light.name =
            lightData.name;


        light.transform.SetPosition(
            lightData.position
        );


        light.transform.SetRotation(
            lightData.rotation
        );


        light.color =
            lightData.color;


        light.intensity =
            lightData.intensity;


        light.range =
            lightData.range;


        light.innerAngle =
            lightData.innerAngle;


        light.outerAngle =
            lightData.outerAngle;


        light.selectionRadius =
            lightData.selectionRadius;


        light.enabled =
            lightData.enabled;
    }
}

}


// ============================================================
// Load level
// ============================================================

bool LevelLoader::Load(
    const std::filesystem::path& path,
    Scene& scene,
    LightManager& lightManager
)
{
    // ========================================================
    // Open level file
    // ========================================================

    std::ifstream file(
        path
    );


    if (
        !file.is_open()
    )
    {
        std::cerr
            << "[LevelLoader] Failed to open level: "
            << path
            << '\n';

        return false;
    }


    // ========================================================
    // Parse JSON file
    // ========================================================

    nlohmann::json json;


    try
    {
        file >> json;
    }
    catch (
        const nlohmann::json::parse_error& error
    )
    {
        std::cerr
            << "[LevelLoader] JSON parse error in "
            << path
            << ":\n"
            << error.what()
            << '\n';

        return false;
    }


    // ========================================================
    // Convert JSON into neutral LevelData
    // ========================================================

    LevelData levelData;


    try
    {
        if (
            !ParseLevelData(
                json,
                levelData
            )
        )
        {
            return false;
        }
    }
    catch (
        const nlohmann::json::exception& error
    )
    {
        std::cerr
            << "[LevelLoader] Invalid level data in "
            << path
            << ":\n"
            << error.what()
            << '\n';

        return false;
    }


    // ========================================================
    // Build runtime scene
    // ========================================================

    BuildLevel(
        levelData,
        scene,
        lightManager
    );


    std::cout
        << "[LevelLoader] Loaded level: "
        << path
        << '\n';


    return true;
}

}
