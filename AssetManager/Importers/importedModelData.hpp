#ifndef IMPORTED_MODEL_DATA_HPP
#define IMPORTED_MODEL_DATA_HPP

#include <glm/glm.hpp>

#include <filesystem>
#include <string>
#include <vector>


namespace AssetManager
{

// ============================================================
// Neutral imported vertex data
//
// This is CPU-side asset data.
//
// It is deliberately separate from Renderer::Mesh ownership
// and OpenGL VAO/VBO/EBO objects.
// ============================================================

struct ImportedVertex
{
    glm::vec3 position{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec3 normal{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec2 texCoords{
        0.0f,
        0.0f
    };

    glm::vec3 tangent{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec3 bitangent{
        0.0f,
        0.0f,
        0.0f
    };
};


// ============================================================
// One imported material
//
// These are CPU-side texture paths.
//
// No OpenGL texture IDs are created by the importer.
// MaterialBuilder later converts these paths into TextureHandle
// values. TextureManager owns and uploads the GPU resources.
// ============================================================

struct ImportedMaterialData
{
    std::string name{
        "Unnamed Material"
    };

    std::filesystem::path baseColorPath;

    std::filesystem::path ambientOcclusionPath;

    std::filesystem::path metallicPath;

    std::filesystem::path normalPath;

    std::filesystem::path roughnessPath;
};


// ============================================================
// One imported mesh
//
// materialIndex points into:
//
// ImportedModelData::materials
//
// Assimp provides this through:
//
// aiMesh::mMaterialIndex
// ============================================================

struct ImportedMeshData
{
    std::vector<ImportedVertex> vertices;

    std::vector<unsigned int> indices;

    unsigned int materialIndex =
        0;
};


// ============================================================
// Complete imported model
//
// meshes:
// Geometry imported from the model.
//
// materials:
// Every material imported from the model file.
// ============================================================

struct ImportedModelData
{
    std::vector<ImportedMeshData> meshes;

    std::vector<ImportedMaterialData> materials;
};

}


#endif
