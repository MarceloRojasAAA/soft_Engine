#pragma once

#include "../../Renderer/textureTypes.hpp"

#include <filesystem>


namespace AssetManager::TextureLoader
{

    [[nodiscard]]
    TextureData Load(
        const std::filesystem::path& path,
        const TextureLoadOptions& options = {}
    );

}

