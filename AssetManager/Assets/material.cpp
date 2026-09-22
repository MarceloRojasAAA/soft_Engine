#include "material.hpp"

#include "../../OpenGL/GL_shader.h"
#include "../../Renderer/textureManager.hpp"

#include <cstdint>


Material::Material(
    const std::string& name
)
    :
    name(name)
{
}


void Material::SetTexture(
    TextureType type,
    TextureHandle texture
)
{
    switch (
        type
    )
    {
        case TextureType::BaseColor:
        {
            baseColorTexture =
                texture;

            break;
        }


        case TextureType::AmbientOcclusion:
        {
            ambientOcclusionTexture =
                texture;

            break;
        }


        case TextureType::Metallic:
        {
            metallicTexture =
                texture;

            break;
        }


        case TextureType::Normal:
        {
            normalTexture =
                texture;

            break;
        }


        case TextureType::Roughness:
        {
            roughnessTexture =
                texture;

            break;
        }


        case TextureType::Emissive:
        {
            emissiveTexture =
                texture;

            break;
        }


        case TextureType::Unknown:
        {
            break;
        }
    }
}


TextureHandle Material::GetTexture(
    TextureType type
) const
{
    switch (
        type
    )
    {
        case TextureType::BaseColor:
        {
            return baseColorTexture;
        }


        case TextureType::AmbientOcclusion:
        {
            return ambientOcclusionTexture;
        }


        case TextureType::Metallic:
        {
            return metallicTexture;
        }


        case TextureType::Normal:
        {
            return normalTexture;
        }


        case TextureType::Roughness:
        {
            return roughnessTexture;
        }


        case TextureType::Emissive:
        {
            return emissiveTexture;
        }


        case TextureType::Unknown:
        {
            return {};
        }
    }


    return {};
}


void Material::bindMaterial(
    Shader& shader,
    const TextureManager& textureManager
) const
{
    const bool hasBaseColor =
        textureManager.Bind(
            baseColorTexture,
            0
        );


    const bool hasAO =
        textureManager.Bind(
            ambientOcclusionTexture,
            1
        );


    const bool hasMetallic =
        textureManager.Bind(
            metallicTexture,
            2
        );


    const bool hasNormal =
        textureManager.Bind(
            normalTexture,
            3
        );


    const bool hasRoughness =
        textureManager.Bind(
            roughnessTexture,
            4
        );


    // ========================================================
    // Connect shader samplers to texture bindings
    // ========================================================

    shader.setInt(
        "texture_basecolor",
        0
    );

    shader.setInt(
        "texture_ao",
        1
    );

    shader.setInt(
        "texture_metallic",
        2
    );

    shader.setInt(
        "texture_normal",
        3
    );

    shader.setInt(
        "texture_roughness",
        4
    );


    // ========================================================
    // Tell the shader which maps are available
    // ========================================================

    shader.setBool(
        "hasBaseColorMap",
        hasBaseColor
    );

    shader.setBool(
        "hasAOMap",
        hasAO
    );

    shader.setBool(
        "hasMetallicMap",
        hasMetallic
    );

    shader.setBool(
        "hasNormalMap",
        hasNormal
    );

    shader.setBool(
        "hasRoughnessMap",
        hasRoughness
    );


    Apply(
        shader
    );
}


void Material::Apply(
    Shader& shader
) const
{
    shader.setVec3(
        "material.ambient",
        ambient
    );

    shader.setVec3(
        "material.diffuse",
        diffuse
    );

    shader.setVec3(
        "material.specular",
        specular
    );

    shader.setFloat(
        "material.shininess",
        shininess
    );
}


const std::string&
Material::GetName() const
{
    return name;
}
