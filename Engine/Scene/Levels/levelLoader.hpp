#pragma once

#include <filesystem>


class Scene;
class LightManager;


namespace Levels
{

class LevelLoader
{
public:

    // ========================================================
    // Load
    //
    // Reads a JSON level file and populates:
    //
    // - Scene objects
    // - Point lights
    // - Spot lights
    // - Directional sun
    //
    // Models are loaded and owned by AssetManager.
    // ========================================================

    static bool Load(
        const std::filesystem::path& path,
        Scene& scene,
        LightManager& lightManager
    );
};

}