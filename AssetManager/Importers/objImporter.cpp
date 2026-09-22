#include "objImporter.hpp"

#include <assimp/Importer.hpp>
#include <assimp/material.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>


namespace AssetManager
{

// ============================================================
// Import OBJ
// ============================================================

ImportedModelData OBJImporter::Import(
    const std::filesystem::path& path
)
{
    ImportedModelData output;


    Assimp::Importer importer;


    const aiScene* scene =
        importer.ReadFile(
            path.string(),

            aiProcess_Triangulate |
            aiProcess_GenSmoothNormals |
            aiProcess_FlipUVs |
            aiProcess_CalcTangentSpace
        );


    // ========================================================
    // Validate
    // ========================================================

    if (
        scene == nullptr ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) ||
        scene->mRootNode == nullptr
    )
    {
        std::cerr
            << "ERROR::OBJ_IMPORTER::ASSIMP::"
            << importer.GetErrorString()
            << std::endl;

        return output;
    }


    // ========================================================
    // Import materials
    //
    // Preserve Assimp material ordering because every mesh's
    // mMaterialIndex references this array.
    // ========================================================

    output.materials.reserve(
        scene->mNumMaterials
    );


    for (
        unsigned int materialIndex = 0;
        materialIndex < scene->mNumMaterials;
        ++materialIndex
    )
    {
        aiMaterial* material =
            scene->mMaterials[
                materialIndex
            ];


        output.materials.push_back(
            processMaterial(
                material,
                path.parent_path()
            )
        );
    }


    // ========================================================
    // OBJ is treated as already-baked geometry.
    //
    // We process Assimp meshes directly.
    //
    // No node hierarchy transform multiplication here.
    // ========================================================

    output.meshes.reserve(
        scene->mNumMeshes
    );


    for (
        unsigned int i = 0;
        i < scene->mNumMeshes;
        ++i
    )
    {
        aiMesh* mesh =
            scene->mMeshes[i];


        if (
            mesh == nullptr
        )
        {
            continue;
        }


        output.meshes.push_back(
            processMesh(
                mesh
            )
        );
    }


    // ========================================================
    // Debug output
    // ========================================================

    std::cout
        << "OBJ_IMPORTER::IMPORTED_MESHES: "
        << output.meshes.size()
        << std::endl;


    std::cout
        << "OBJ_IMPORTER::IMPORTED_MATERIALS: "
        << output.materials.size()
        << std::endl;


    return output;
}


// ============================================================
// Convert one OBJ mesh
// ============================================================

ImportedMeshData OBJImporter::processMesh(
    aiMesh* mesh
)
{
    ImportedMeshData output;


    if (
        mesh == nullptr
    )
    {
        return output;
    }


    // ========================================================
    // Preserve material assignment
    // ========================================================

    output.materialIndex =
        mesh->mMaterialIndex;


    output.vertices.reserve(
        mesh->mNumVertices
    );


    output.indices.reserve(
        mesh->mNumFaces *
        3
    );


    // ========================================================
    // Vertices
    //
    // No hierarchy transform multiplication.
    // ========================================================

    for (
        unsigned int i = 0;
        i < mesh->mNumVertices;
        ++i
    )
    {
        ImportedVertex vertex{};


        // ====================================================
        // Position
        // ====================================================

        vertex.position =
            glm::vec3(
                mesh->mVertices[i].x,
                mesh->mVertices[i].y,
                mesh->mVertices[i].z
            );


        // ====================================================
        // Normal
        // ====================================================

        if (
            mesh->HasNormals() &&
            mesh->mNormals != nullptr
        )
        {
            vertex.normal =
                glm::normalize(
                    glm::vec3(
                        mesh->mNormals[i].x,
                        mesh->mNormals[i].y,
                        mesh->mNormals[i].z
                    )
                );
        }
        else
        {
            vertex.normal =
                glm::vec3(
                    0.0f,
                    1.0f,
                    0.0f
                );
        }


        // ====================================================
        // UV
        // ====================================================

        if (
            mesh->HasTextureCoords(
                0
            ) &&
            mesh->mTextureCoords[0] != nullptr
        )
        {
            vertex.texCoords =
                glm::vec2(
                    mesh->mTextureCoords[0][i].x,
                    mesh->mTextureCoords[0][i].y
                );
        }
        else
        {
            vertex.texCoords =
                glm::vec2(
                    0.0f,
                    0.0f
                );
        }


        // ====================================================
        // Tangent / Bitangent
        // ====================================================

        if (
            mesh->HasTangentsAndBitangents() &&
            mesh->mTangents != nullptr &&
            mesh->mBitangents != nullptr
        )
        {
            vertex.tangent =
                glm::normalize(
                    glm::vec3(
                        mesh->mTangents[i].x,
                        mesh->mTangents[i].y,
                        mesh->mTangents[i].z
                    )
                );


            vertex.bitangent =
                glm::normalize(
                    glm::vec3(
                        mesh->mBitangents[i].x,
                        mesh->mBitangents[i].y,
                        mesh->mBitangents[i].z
                    )
                );
        }
        else
        {
            vertex.tangent =
                glm::vec3(
                    0.0f
                );


            vertex.bitangent =
                glm::vec3(
                    0.0f
                );
        }


        output.vertices.push_back(
            vertex
        );
    }


    // ========================================================
    // Indices
    // ========================================================

    for (
        unsigned int i = 0;
        i < mesh->mNumFaces;
        ++i
    )
    {
        const aiFace& face =
            mesh->mFaces[i];


        for (
            unsigned int j = 0;
            j < face.mNumIndices;
            ++j
        )
        {
            output.indices.push_back(
                face.mIndices[j]
            );
        }
    }


    return output;
}


// ============================================================
// Convert one OBJ material
// ============================================================

ImportedMaterialData OBJImporter::processMaterial(
    aiMaterial* material,
    const std::filesystem::path& modelDirectory
)
{
    ImportedMaterialData output;


    if (
        material == nullptr
    )
    {
        return output;
    }


    // ========================================================
    // Material name
    // ========================================================

    aiString assimpMaterialName;


    if (
        material->Get(
            AI_MATKEY_NAME,
            assimpMaterialName
        ) ==
        AI_SUCCESS
    )
    {
        output.name =
            assimpMaterialName.C_Str();
    }


    if (
        output.name.empty()
    )
    {
        output.name =
            "Unnamed Material";
    }


    const std::filesystem::path textureDirectory =
        modelDirectory /
        "textures";


    // ========================================================
    // Base color / diffuse
    // ========================================================

    aiString texturePath;


    if (
        material->GetTexture(
            aiTextureType_BASE_COLOR,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.baseColorPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }
    else if (
        material->GetTexture(
            aiTextureType_DIFFUSE,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.baseColorPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }


    if (
        output.baseColorPath.empty() ||
        !std::filesystem::exists(
            output.baseColorPath
        )
    )
    {
        output.baseColorPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "basecolor",
                    "base_color",
                    "albedo",
                    "diffuse"
                }
            );
    }


    // ========================================================
    // Normal map
    // ========================================================

    if (
        material->GetTexture(
            aiTextureType_NORMALS,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.normalPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }
    else if (
        material->GetTexture(
            aiTextureType_HEIGHT,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.normalPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }


    if (
        output.normalPath.empty() ||
        !std::filesystem::exists(
            output.normalPath
        )
    )
    {
        output.normalPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "normal"
                }
            );
    }


    // ========================================================
    // Metallic
    // ========================================================

    if (
        material->GetTexture(
            aiTextureType_METALNESS,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.metallicPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }


    if (
        output.metallicPath.empty() ||
        !std::filesystem::exists(
            output.metallicPath
        )
    )
    {
        output.metallicPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "metalness",
                    "metallic"
                }
            );
    }


    // ========================================================
    // Roughness
    // ========================================================

    if (
        material->GetTexture(
            aiTextureType_DIFFUSE_ROUGHNESS,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.roughnessPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }


    if (
        output.roughnessPath.empty() ||
        !std::filesystem::exists(
            output.roughnessPath
        )
    )
    {
        output.roughnessPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "roughness"
                }
            );
    }


    // ========================================================
    // Ambient occlusion
    // ========================================================

    if (
        material->GetTexture(
            aiTextureType_AMBIENT_OCCLUSION,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.ambientOcclusionPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }
    else if (
        material->GetTexture(
            aiTextureType_LIGHTMAP,
            0,
            &texturePath
        ) ==
        AI_SUCCESS
    )
    {
        output.ambientOcclusionPath =
            (
                modelDirectory /
                texturePath.C_Str()
            ).lexically_normal();
    }


    if (
        output.ambientOcclusionPath.empty() ||
        !std::filesystem::exists(
            output.ambientOcclusionPath
        )
    )
    {
        output.ambientOcclusionPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "ambientocclusion",
                    "ambient_occlusion",
                    "occlusion",
                    "_ao"
                }
            );
    }


    // ========================================================
    // Debug output
    // ========================================================

    std::cout
        << "OBJ_MATERIAL: "
        << output.name
        << std::endl;


    return output;
}


// ============================================================
// Find texture belonging to one material
// ============================================================

std::filesystem::path OBJImporter::findMaterialTexture(
    const std::filesystem::path& textureDirectory,
    const std::string& materialName,
    const std::vector<std::string>& keywords
)
{
    if (
        textureDirectory.empty() ||
        !std::filesystem::exists(
            textureDirectory
        ) ||
        !std::filesystem::is_directory(
            textureDirectory
        )
    )
    {
        return {};
    }


    const std::string normalizedMaterialName =
        toLower(
            materialName
        );


    for (
        const std::filesystem::directory_entry& entry :
        std::filesystem::directory_iterator(
            textureDirectory
        )
    )
    {
        if (
            !entry.is_regular_file()
        )
        {
            continue;
        }


        const std::filesystem::path filePath =
            entry.path();


        const std::string extension =
            toLower(
                filePath.extension().string()
            );


        if (
            extension != ".png" &&
            extension != ".jpg" &&
            extension != ".jpeg" &&
            extension != ".tga" &&
            extension != ".bmp"
        )
        {
            continue;
        }


        const std::string normalizedFilename =
            toLower(
                filePath.filename().string()
            );


        if (
            normalizedFilename.find(
                normalizedMaterialName
            ) ==
            std::string::npos
        )
        {
            continue;
        }


        for (
            const std::string& keyword :
            keywords
        )
        {
            if (
                normalizedFilename.find(
                    toLower(
                        keyword
                    )
                ) !=
                std::string::npos
            )
            {
                return filePath.lexically_normal();
            }
        }
    }


    return {};
}


// ============================================================
// Lowercase helper
// ============================================================

std::string OBJImporter::toLower(
    std::string value
)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),

        [](
            unsigned char character
        )
        {
            return static_cast<char>(
                std::tolower(
                    character
                )
            );
        }
    );


    return value;
}

}
