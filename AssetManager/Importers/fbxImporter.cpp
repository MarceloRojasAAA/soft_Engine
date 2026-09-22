#include "fbxImporter.hpp"

#include <assimp/Importer.hpp>
#include <assimp/material.h>
#include <assimp/matrix3x3.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <glm/glm.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <initializer_list>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>


namespace AssetManager
{

namespace
{

constexpr float FBX_IMPORT_SCALE =
    0.01f;


// ============================================================
// String helpers
// ============================================================

std::string lowerAscii(
    std::string value
)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),

        [](
            const unsigned char character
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


std::string normalizeAssetName(
    std::string value
)
{
    value =
        lowerAscii(
            std::move(
                value
            )
        );


    std::string output;

    output.reserve(
        value.size()
    );


    for (
        const unsigned char character :
        value
    )
    {
        if (
            std::isalnum(
                character
            )
        )
        {
            output.push_back(
                static_cast<char>(
                    character
                )
            );
        }
    }


    const std::vector<std::string> removableSuffixes =
    {
        "material",
        "mat"
    };


    for (
        const std::string& suffix :
        removableSuffixes
    )
    {
        if (
            output.size() > suffix.size() &&
            output.ends_with(
                suffix
            )
        )
        {
            output.erase(
                output.size() -
                suffix.size()
            );

            break;
        }
    }


    return output;
}


bool isGenericMaterialName(
    const std::string& materialName
)
{
    const std::string normalized =
        normalizeAssetName(
            materialName
        );


    return
        normalized.empty() ||
        normalized == "default" ||
        normalized == "defaultmaterial" ||
        normalized == "material" ||
        normalized == "unnamed" ||
        normalized == "unnamedmaterial";
}


// ============================================================
// Texture file helpers
// ============================================================

bool isSupportedTextureFile(
    const std::filesystem::path& path
)
{
    const std::string extension =
        lowerAscii(
            path.extension().string()
        );


    return
        extension == ".png" ||
        extension == ".jpg" ||
        extension == ".jpeg" ||
        extension == ".tga" ||
        extension == ".bmp";
}


std::filesystem::path findTextureByFilename(
    const std::filesystem::path& searchDirectory,
    const std::filesystem::path& requestedFilename
)
{
    if (
        searchDirectory.empty() ||
        requestedFilename.empty()
    )
    {
        return {};
    }


    std::error_code error;


    if (
        !std::filesystem::exists(
            searchDirectory,
            error
        ) ||
        !std::filesystem::is_directory(
            searchDirectory,
            error
        )
    )
    {
        return {};
    }


    const std::string wantedFilename =
        lowerAscii(
            requestedFilename.filename().string()
        );


    std::filesystem::recursive_directory_iterator iterator(
        searchDirectory,
        std::filesystem::directory_options::skip_permission_denied,
        error
    );


    const std::filesystem::recursive_directory_iterator end;


    while (
        iterator != end
    )
    {
        if (
            error
        )
        {
            error.clear();

            iterator.increment(
                error
            );

            continue;
        }


        const std::filesystem::directory_entry& entry =
            *iterator;


        if (
            entry.is_regular_file(
                error
            ) &&
            isSupportedTextureFile(
                entry.path()
            ) &&
            lowerAscii(
                entry.path().filename().string()
            ) ==
            wantedFilename
        )
        {
            return entry.path().lexically_normal();
        }


        iterator.increment(
            error
        );
    }


    return {};
}


std::filesystem::path resolveTextureReference(
    const aiString& assimpTexturePath,
    const std::filesystem::path& modelDirectory,
    const std::filesystem::path& textureDirectory
)
{
    std::string rawPath =
        assimpTexturePath.C_Str();


    if (
        rawPath.empty()
    )
    {
        return {};
    }


    if (
        rawPath.front() == '*'
    )
    {
        std::cerr
            << "WARNING::FBX_IMPORTER::EMBEDDED_TEXTURE_UNSUPPORTED: "
            << rawPath
            << std::endl;


        return {};
    }


    std::replace(
        rawPath.begin(),
        rawPath.end(),
        '\\',
        '/'
    );


    const std::filesystem::path referencedPath =
        std::filesystem::path(
            rawPath
        ).lexically_normal();


    const std::filesystem::path filename =
        referencedPath.filename();


    const std::vector<std::filesystem::path> candidates =
    {
        referencedPath,
        modelDirectory / referencedPath,
        modelDirectory / filename,
        textureDirectory / referencedPath,
        textureDirectory / filename
    };


    for (
        const std::filesystem::path& candidate :
        candidates
    )
    {
        std::error_code error;


        if (
            !candidate.empty() &&
            std::filesystem::exists(
                candidate,
                error
            ) &&
            std::filesystem::is_regular_file(
                candidate,
                error
            )
        )
        {
            return candidate.lexically_normal();
        }
    }


    std::filesystem::path recoveredPath =
        findTextureByFilename(
            textureDirectory,
            filename
        );


    if (
        !recoveredPath.empty()
    )
    {
        return recoveredPath;
    }


    return findTextureByFilename(
        modelDirectory,
        filename
    );
}


std::filesystem::path findReferencedTexture(
    aiMaterial* material,
    const std::initializer_list<aiTextureType>& textureTypes,
    const std::filesystem::path& modelDirectory,
    const std::filesystem::path& textureDirectory
)
{
    if (
        material == nullptr
    )
    {
        return {};
    }


    for (
        const aiTextureType textureType :
        textureTypes
    )
    {
        const unsigned int textureCount =
            material->GetTextureCount(
                textureType
            );


        for (
            unsigned int textureIndex = 0;
            textureIndex < textureCount;
            ++textureIndex
        )
        {
            aiString referencedPath;


            if (
                material->GetTexture(
                    textureType,
                    textureIndex,
                    &referencedPath
                ) !=
                AI_SUCCESS
            )
            {
                continue;
            }


            const std::filesystem::path resolvedPath =
                resolveTextureReference(
                    referencedPath,
                    modelDirectory,
                    textureDirectory
                );


            if (
                !resolvedPath.empty()
            )
            {
                return resolvedPath;
            }


            std::cerr
                << "WARNING::FBX_IMPORTER::UNRESOLVED_TEXTURE_REFERENCE: "
                << referencedPath.C_Str()
                << std::endl;
        }
    }


    return {};
}


bool filenameContainsAnyKeyword(
    const std::string& normalizedFilename,
    const std::vector<std::string>& keywords
)
{
    for (
        const std::string& keyword :
        keywords
    )
    {
        const std::string normalizedKeyword =
            normalizeAssetName(
                keyword
            );


        if (
            !normalizedKeyword.empty() &&
            normalizedFilename.find(
                normalizedKeyword
            ) !=
            std::string::npos
        )
        {
            return true;
        }
    }


    return false;
}

}


// ============================================================
// Import FBX
// ============================================================

ImportedModelData FBXImporter::Import(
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


    if (
        scene == nullptr ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) != 0 ||
        scene->mRootNode == nullptr
    )
    {
        std::cerr
            << "ERROR::FBX_IMPORTER::ASSIMP::"
            << importer.GetErrorString()
            << std::endl;


        return output;
    }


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


    const aiMatrix4x4 identityTransform;


    processNode(
        scene->mRootNode,
        scene,
        identityTransform,
        output
    );


    std::cout
        << "FBX_IMPORTER::IMPORTED_MESHES: "
        << output.meshes.size()
        << std::endl;


    std::cout
        << "FBX_IMPORTER::IMPORTED_MATERIALS: "
        << output.materials.size()
        << std::endl;


    std::cout
        << "FBX_IMPORTER::IMPORT_SCALE: "
        << FBX_IMPORT_SCALE
        << std::endl;


    return output;
}


// ============================================================
// Process hierarchy
// ============================================================

void FBXImporter::processNode(
    aiNode* node,
    const aiScene* scene,
    const aiMatrix4x4& parentTransform,
    ImportedModelData& output
)
{
    if (
        node == nullptr ||
        scene == nullptr
    )
    {
        return;
    }


    const aiMatrix4x4 globalTransform =
        parentTransform *
        node->mTransformation;


    for (
        unsigned int i = 0;
        i < node->mNumMeshes;
        ++i
    )
    {
        const unsigned int meshIndex =
            node->mMeshes[i];


        if (
            meshIndex >= scene->mNumMeshes
        )
        {
            std::cerr
                << "ERROR::FBX_IMPORTER::INVALID_MESH_INDEX: "
                << meshIndex
                << std::endl;


            continue;
        }


        aiMesh* mesh =
            scene->mMeshes[
                meshIndex
            ];


        if (
            mesh == nullptr
        )
        {
            continue;
        }


        output.meshes.push_back(
            processMesh(
                mesh,
                globalTransform
            )
        );
    }


    for (
        unsigned int i = 0;
        i < node->mNumChildren;
        ++i
    )
    {
        processNode(
            node->mChildren[i],
            scene,
            globalTransform,
            output
        );
    }
}


// ============================================================
// Process mesh
// ============================================================

ImportedMeshData FBXImporter::processMesh(
    aiMesh* mesh,
    const aiMatrix4x4& transform
)
{
    ImportedMeshData output;


    if (
        mesh == nullptr
    )
    {
        return output;
    }


    output.materialIndex =
        mesh->mMaterialIndex;


    output.vertices.reserve(
        mesh->mNumVertices
    );


    output.indices.reserve(
        mesh->mNumFaces *
        3
    );


    aiMatrix3x3 normalMatrix(
        transform
    );


    normalMatrix.Inverse();
    normalMatrix.Transpose();


    const aiMatrix3x3 linearTransform(
        transform
    );


    for (
        unsigned int vertexIndex = 0;
        vertexIndex < mesh->mNumVertices;
        ++vertexIndex
    )
    {
        ImportedVertex vertex{};


        const aiVector3D transformedPosition =
            transform *
            mesh->mVertices[
                vertexIndex
            ];


        vertex.position =
            glm::vec3(
                transformedPosition.x,
                transformedPosition.y,
                transformedPosition.z
            ) *
            FBX_IMPORT_SCALE;


        if (
            mesh->HasNormals() &&
            mesh->mNormals != nullptr
        )
        {
            aiVector3D transformedNormal =
                normalMatrix *
                mesh->mNormals[
                    vertexIndex
                ];


            transformedNormal.Normalize();


            vertex.normal =
                glm::vec3(
                    transformedNormal.x,
                    transformedNormal.y,
                    transformedNormal.z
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


        constexpr unsigned int UV_CHANNEL =
            0;


        if (
            mesh->HasTextureCoords(
                UV_CHANNEL
            ) &&
            mesh->mTextureCoords[
                UV_CHANNEL
            ] != nullptr
        )
        {
            vertex.texCoords =
                glm::vec2(
                    mesh->mTextureCoords[
                        UV_CHANNEL
                    ][
                        vertexIndex
                    ].x,

                    mesh->mTextureCoords[
                        UV_CHANNEL
                    ][
                        vertexIndex
                    ].y
                );
        }
        else
        {
            vertex.texCoords =
                glm::vec2(
                    0.0f
                );
        }


        if (
            mesh->HasTangentsAndBitangents() &&
            mesh->mTangents != nullptr &&
            mesh->mBitangents != nullptr
        )
        {
            aiVector3D transformedTangent =
                linearTransform *
                mesh->mTangents[
                    vertexIndex
                ];


            aiVector3D transformedBitangent =
                linearTransform *
                mesh->mBitangents[
                    vertexIndex
                ];


            transformedTangent.Normalize();
            transformedBitangent.Normalize();


            vertex.tangent =
                glm::vec3(
                    transformedTangent.x,
                    transformedTangent.y,
                    transformedTangent.z
                );


            vertex.bitangent =
                glm::vec3(
                    transformedBitangent.x,
                    transformedBitangent.y,
                    transformedBitangent.z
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


    for (
        unsigned int faceIndex = 0;
        faceIndex < mesh->mNumFaces;
        ++faceIndex
    )
    {
        const aiFace& face =
            mesh->mFaces[
                faceIndex
            ];


        for (
            unsigned int index = 0;
            index < face.mNumIndices;
            ++index
        )
        {
            output.indices.push_back(
                face.mIndices[
                    index
                ]
            );
        }
    }


    return output;
}


// ============================================================
// Process material
// ============================================================

ImportedMaterialData FBXImporter::processMaterial(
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


    output.baseColorPath =
        findReferencedTexture(
            material,
            {
                aiTextureType_BASE_COLOR,
                aiTextureType_DIFFUSE
            },
            modelDirectory,
            textureDirectory
        );


    output.ambientOcclusionPath =
        findReferencedTexture(
            material,
            {
                aiTextureType_AMBIENT_OCCLUSION,
                aiTextureType_LIGHTMAP
            },
            modelDirectory,
            textureDirectory
        );


    output.metallicPath =
        findReferencedTexture(
            material,
            {
                aiTextureType_METALNESS
            },
            modelDirectory,
            textureDirectory
        );


    output.normalPath =
        findReferencedTexture(
            material,
            {
                aiTextureType_NORMALS,
                aiTextureType_NORMAL_CAMERA,
                aiTextureType_HEIGHT
            },
            modelDirectory,
            textureDirectory
        );


    output.roughnessPath =
        findReferencedTexture(
            material,
            {
                aiTextureType_DIFFUSE_ROUGHNESS
            },
            modelDirectory,
            textureDirectory
        );


    if (
        output.baseColorPath.empty()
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
                    "diffuse",
                    "color"
                }
            );
    }


    if (
        output.ambientOcclusionPath.empty()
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


    if (
        output.metallicPath.empty()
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


    if (
        output.normalPath.empty()
    )
    {
        output.normalPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "normalgl",
                    "normaldx",
                    "normal",
                    "_nrm"
                }
            );
    }


    if (
        output.roughnessPath.empty()
    )
    {
        output.roughnessPath =
            findMaterialTexture(
                textureDirectory,
                output.name,
                {
                    "roughness",
                    "_rough"
                }
            );
    }


    std::cout
        << "MATERIAL: "
        << output.name
        << std::endl;


    std::cout
        << "  BASE_COLOR: "
        << (
            output.baseColorPath.empty()
                ? "NOT FOUND"
                : output.baseColorPath.string()
        )
        << std::endl;


    std::cout
        << "  AO: "
        << (
            output.ambientOcclusionPath.empty()
                ? "NOT FOUND"
                : output.ambientOcclusionPath.string()
        )
        << std::endl;


    std::cout
        << "  METALLIC: "
        << (
            output.metallicPath.empty()
                ? "NOT FOUND"
                : output.metallicPath.string()
        )
        << std::endl;


    std::cout
        << "  NORMAL: "
        << (
            output.normalPath.empty()
                ? "NOT FOUND"
                : output.normalPath.string()
        )
        << std::endl;


    std::cout
        << "  ROUGHNESS: "
        << (
            output.roughnessPath.empty()
                ? "NOT FOUND"
                : output.roughnessPath.string()
        )
        << std::endl;


    return output;
}


// ============================================================
// Fallback texture search
// ============================================================

std::filesystem::path FBXImporter::findMaterialTexture(
    const std::filesystem::path& textureDirectory,
    const std::string& materialName,
    const std::vector<std::string>& keywords
)
{
    std::error_code error;


    if (
        textureDirectory.empty() ||
        !std::filesystem::exists(
            textureDirectory,
            error
        ) ||
        !std::filesystem::is_directory(
            textureDirectory,
            error
        )
    )
    {
        return {};
    }


    const std::string normalizedMaterialName =
        normalizeAssetName(
            materialName
        );


    const bool genericMaterial =
        isGenericMaterialName(
            materialName
        );


    std::filesystem::path bestMatch;

    int bestScore =
        -1;


    std::filesystem::recursive_directory_iterator iterator(
        textureDirectory,
        std::filesystem::directory_options::skip_permission_denied,
        error
    );


    const std::filesystem::recursive_directory_iterator end;


    while (
        iterator != end
    )
    {
        if (
            error
        )
        {
            error.clear();

            iterator.increment(
                error
            );

            continue;
        }


        const std::filesystem::directory_entry& entry =
            *iterator;


        if (
            !entry.is_regular_file(
                error
            ) ||
            !isSupportedTextureFile(
                entry.path()
            )
        )
        {
            iterator.increment(
                error
            );

            continue;
        }


        const std::filesystem::path filePath =
            entry.path();


        const std::string normalizedFilename =
            normalizeAssetName(
                filePath.stem().string()
            );


        if (
            !filenameContainsAnyKeyword(
                normalizedFilename,
                keywords
            )
        )
        {
            iterator.increment(
                error
            );

            continue;
        }


        int score =
            0;


        if (
            genericMaterial
        )
        {
            // Generic FBX materials cannot be matched by material name.
            // Accept the best texture based on map-type keywords.
            score +=
                10;
        }
        else if (
            normalizedFilename.find(
                normalizedMaterialName
            ) !=
            std::string::npos
        )
        {
            score +=
                100;
        }
        else if (
            normalizedMaterialName.find(
                normalizedFilename
            ) !=
            std::string::npos
        )
        {
            score +=
                50;
        }
        else
        {
            iterator.increment(
                error
            );

            continue;
        }


        // Prefer exact and shorter matches.
        for (
            const std::string& keyword :
            keywords
        )
        {
            const std::string normalizedKeyword =
                normalizeAssetName(
                    keyword
                );


            if (
                normalizedFilename.ends_with(
                    normalizedKeyword
                )
            )
            {
                score +=
                    20;

                break;
            }
        }


        if (
            !genericMaterial &&
            normalizedFilename.size() >
            normalizedMaterialName.size()
        )
        {
            score -=
                static_cast<int>(
                    normalizedFilename.size() -
                    normalizedMaterialName.size()
                );
        }


        if (
            score > bestScore
        )
        {
            bestScore =
                score;

            bestMatch =
                filePath.lexically_normal();
        }


        iterator.increment(
            error
        );
    }


    if (
        genericMaterial &&
        !bestMatch.empty()
    )
    {
        std::cout
            << "FBX_IMPORTER::GENERIC_MATERIAL_TEXTURE_FALLBACK: "
            << materialName
            << " -> "
            << bestMatch.string()
            << std::endl;
    }


    return bestMatch;
}


// ============================================================
// Public lowercase helper
// ============================================================

std::string FBXImporter::toLower(
    std::string value
)
{
    return lowerAscii(
        std::move(
            value
        )
    );
}

}
