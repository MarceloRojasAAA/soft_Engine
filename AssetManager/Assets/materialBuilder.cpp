#include "materialBuilder.hpp"

#include "../Importers/importedModelData.hpp"

#include "../../Renderer/textureManager.hpp"


namespace AssetManager
{

MaterialBuilder::MaterialBuilder(
    TextureManager& textureManager
)
    :
    textureManager(textureManager)
{
}


Material MaterialBuilder::Build(
    const ImportedMaterialData& importedMaterial
) const
{
    Material material(
        importedMaterial.name
    );


    LoadTexture(
        material,
        importedMaterial.baseColorPath,
        TextureType::BaseColor
    );


    LoadTexture(
        material,
        importedMaterial.ambientOcclusionPath,
        TextureType::AmbientOcclusion
    );


    LoadTexture(
        material,
        importedMaterial.metallicPath,
        TextureType::Metallic
    );


    LoadTexture(
        material,
        importedMaterial.normalPath,
        TextureType::Normal
    );


    LoadTexture(
        material,
        importedMaterial.roughnessPath,
        TextureType::Roughness
    );


    return material;
}


void MaterialBuilder::LoadTexture(
    Material& material,
    const std::filesystem::path& texturePath,
    TextureType textureType
) const
{
    if (
        texturePath.empty()
    )
    {
        return;
    }


    TextureLoadOptions options{};


    if (
        textureType == TextureType::BaseColor ||
        textureType == TextureType::Emissive
    )
    {
        options.colorSpace =
            TextureColorSpace::SRGB;
    }


    const TextureHandle texture =
        textureManager.Load(
            texturePath,
            options
        );


    if (
        !texture
    )
    {
        return;
    }


    material.SetTexture(
        textureType,
        texture
    );
}

}

