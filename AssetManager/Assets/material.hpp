#pragma once

#include "../../Renderer/textureHandle.hpp"
#include "../../Renderer/textureTypes.hpp"

#include <glm/glm.hpp>

#include <string>


class Shader;
class TextureManager;


class Material
{
public:

    Material() = default;

    explicit Material(
        const std::string& name
    );


    // ========================================================
    // Material properties
    // ========================================================

    glm::vec3 ambient{
        1.0f
    };

    glm::vec3 diffuse{
        1.0f
    };

    glm::vec3 specular{
        1.0f
    };

    float shininess{
        92.0f
    };


    // ========================================================
    // Textures
    // ========================================================

    void SetTexture(
        TextureType type,
        TextureHandle texture
    );


    [[nodiscard]]
    TextureHandle GetTexture(
        TextureType type
    ) const;


    // ========================================================
    // Rendering
    // ========================================================

    void bindMaterial(
        Shader& shader,
        const TextureManager& textureManager
    ) const;

    void Apply(
        Shader& shader
    ) const;


    // ========================================================
    // Read-only access
    // ========================================================

    [[nodiscard]]
    const std::string&
    GetName() const;


private:

    std::string name{
        "Unnamed Material"
    };

    TextureHandle baseColorTexture;

    TextureHandle ambientOcclusionTexture;

    TextureHandle metallicTexture;

    TextureHandle normalTexture;

    TextureHandle roughnessTexture;

    TextureHandle emissiveTexture;
};
