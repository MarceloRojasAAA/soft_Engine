#ifndef FBX_IMPORTER_HPP
#define FBX_IMPORTER_HPP

#include <assimp/material.h>
#include <assimp/matrix4x4.h>
#include <assimp/scene.h>

#include <filesystem>
#include <string>
#include <vector>

#include "importedModelData.hpp"


namespace AssetManager
{

class FBXImporter
{

public:

    [[nodiscard]]
    static ImportedModelData Import(
        const std::filesystem::path& path
    );


private:

    // ========================================================
    // Scene hierarchy
    // ========================================================

    static void processNode(
        aiNode* node,
        const aiScene* scene,
        const aiMatrix4x4& parentTransform,
        ImportedModelData& output
    );


    // ========================================================
    // Mesh conversion
    // ========================================================

    [[nodiscard]]
    static ImportedMeshData processMesh(
        aiMesh* mesh,
        const aiMatrix4x4& transform
    );


    // ========================================================
    // Material conversion
    // ========================================================

    [[nodiscard]]
    static ImportedMaterialData processMaterial(
        aiMaterial* material,
        const std::filesystem::path& modelDirectory
    );


    // ========================================================
    // Texture resolution
    // ========================================================

    [[nodiscard]]
    static std::filesystem::path findMaterialTexture(
        const std::filesystem::path& textureDirectory,
        const std::string& materialName,
        const std::vector<std::string>& keywords
    );


    // ========================================================
    // String utility
    // ========================================================

    [[nodiscard]]
    static std::string toLower(
        std::string value
    );

};

}


#endif
