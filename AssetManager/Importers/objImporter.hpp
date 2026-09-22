#ifndef OBJ_IMPORTER_HPP
#define OBJ_IMPORTER_HPP

#include <assimp/material.h>
#include <assimp/scene.h>

#include <filesystem>
#include <string>
#include <vector>

#include "importedModelData.hpp"


namespace AssetManager
{

class OBJImporter
{

public:

    [[nodiscard]]
    static ImportedModelData Import(
        const std::filesystem::path& path
    );


private:

    // ========================================================
    // Mesh conversion
    // ========================================================

    [[nodiscard]]
    static ImportedMeshData processMesh(
        aiMesh* mesh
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
    // String helper
    // ========================================================

    [[nodiscard]]
    static std::string toLower(
        std::string value
    );

};

}


#endif
