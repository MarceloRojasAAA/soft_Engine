#pragma once

#include "material.hpp"

#include <filesystem>


class TextureManager;


namespace AssetManager
{
    struct ImportedMaterialData;


    class MaterialBuilder
    {
    public:

        explicit MaterialBuilder(
            TextureManager& textureManager
        );


        [[nodiscard]]
        Material Build(
            const ImportedMaterialData& importedMaterial
        ) const;


    private:

        void LoadTexture(
            Material& material,
            const std::filesystem::path& texturePath,
            TextureType textureType
        ) const;


        TextureManager& textureManager;
    };
}

