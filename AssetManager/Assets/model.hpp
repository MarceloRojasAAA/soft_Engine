#ifndef MODEL_HPP
#define MODEL_HPP

#include <filesystem>
#include <string>
#include <vector>

#include "../../OpenGL/GL_mesh.hpp"
#include "../../OpenGL/GL_shader.h"
#include "../../Renderer/textureManager.hpp"

#include "../Loaders/modelLoader.h"

#include "material.hpp"


namespace AssetManager
{
    struct ImportedMaterialData;
}


class Model
{
public:

    // ========================================================
    // Lifetime
    // ========================================================

    explicit Model(
        const std::string& path,
        TextureManager& textureManager = TextureManager::Get()
    );

    ~Model() = default;


    Model(
        const Model&
    ) = delete;

    Model& operator=(
        const Model&
    ) = delete;

    Model(
        Model&&
    ) = delete;

    Model& operator=(
        Model&&
    ) = delete;


    // ========================================================
    // Draw
    // ========================================================

    void Draw(
        Shader& shader
    );


    // ========================================================
    // Read-only access
    // ========================================================

    [[nodiscard]]
    const std::vector<Mesh>&
    GetMeshes() const;


    [[nodiscard]]
    const std::vector<Material>&
    GetMaterials() const;


private:

    // ========================================================
    // Runtime model data
    // ========================================================

    std::vector<Mesh> meshes;

    std::vector<Material> materials;

    Material fallbackMaterial{
        "Fallback Material"
    };


    // ========================================================
    // Resolved model paths
    // ========================================================

    AssetManager::ModelAssetPaths assetPaths;


    TextureManager& textureManager;


    // ========================================================
    // Runtime model construction
    // ========================================================

    void loadModel(
        const std::string& path
    );


    void loadMaterials(
        const std::vector<
            AssetManager::ImportedMaterialData
        >& importedMaterials
    );

};


#endif
