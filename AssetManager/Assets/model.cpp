#include "model.hpp"

#include "materialBuilder.hpp"
#include "../Importers/modelImporter.hpp"
#include "../Importers/importedModelData.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>


Model::Model(
    const std::string& path,
    TextureManager& textureManager
)
    :
    textureManager(textureManager)
{
    loadModel(
        path
    );
}


void Model::Draw(
    Shader& shader
)
{
    for (
        const Mesh& mesh :
        meshes
    )
    {
        const unsigned int materialIndex =
            mesh.GetMaterialIndex();


        if (
            materialIndex < materials.size()
        )
        {
            materials[
                materialIndex
            ].bindMaterial(
                shader,
                textureManager
            );
        }
        else
        {
            fallbackMaterial.bindMaterial(
                shader,
                textureManager
            );
        }


        mesh.Draw();
    }
}


const std::vector<Mesh>&
Model::GetMeshes() const
{
    return meshes;
}


const std::vector<Material>&
Model::GetMaterials() const
{
    return materials;
}


void Model::loadModel(
    const std::string& path
)
{
    try
    {
        assetPaths =
            AssetManager::ModelLoader::resolveModelAssets(
                std::filesystem::path(
                    path
                )
            );
    }
    catch (
        const std::exception& error
    )
    {
        std::cerr
            << "ERROR::MODEL::ASSET_RESOLUTION_FAILED: "
            << error.what()
            << std::endl;

        return;
    }


    const AssetManager::ImportedModelData importedModel =
        AssetManager::ModelImporter::Import(
            assetPaths.modelPath
        );


    meshes.clear();

    materials.clear();


    loadMaterials(
        importedModel.materials
    );


    meshes.reserve(
        importedModel.meshes.size()
    );


    for (
        const AssetManager::ImportedMeshData& importedMesh :
        importedModel.meshes
    )
    {
        if (
            importedMesh.vertices.empty() ||
            importedMesh.indices.empty()
        )
        {
            continue;
        }


        std::vector<Vertex> vertices;

        vertices.reserve(
            importedMesh.vertices.size()
        );


        for (
            const AssetManager::ImportedVertex& importedVertex :
            importedMesh.vertices
        )
        {
            Vertex vertex{};

            vertex.Position =
                importedVertex.position;

            vertex.Normal =
                importedVertex.normal;

            vertex.TexCoords =
                importedVertex.texCoords;

            vertex.Tangent =
                importedVertex.tangent;

            vertex.Bitangent =
                importedVertex.bitangent;


            vertices.push_back(
                vertex
            );
        }


        meshes.emplace_back(
            vertices,
            importedMesh.indices,
            importedMesh.materialIndex
        );
    }


    std::cout
        << "MODEL::RUNTIME_MESHES_CREATED: "
        << meshes.size()
        << std::endl;


    std::cout
        << "MODEL::RUNTIME_MATERIALS_CREATED: "
        << materials.size()
        << std::endl;


    std::cout
        << "TEXTURE_MANAGER::LOADED_TEXTURES: "
        << textureManager.GetLoadedTextureCount()
        << std::endl;
}


void Model::loadMaterials(
    const std::vector<
        AssetManager::ImportedMaterialData
    >& importedMaterials
)
{
    materials.clear();

    materials.reserve(
        importedMaterials.size()
    );


    const AssetManager::MaterialBuilder materialBuilder(
        textureManager
    );


    for (
        const AssetManager::ImportedMaterialData& importedMaterial :
        importedMaterials
    )
    {
        materials.push_back(
            materialBuilder.Build(
                importedMaterial
            )
        );
    }
}
