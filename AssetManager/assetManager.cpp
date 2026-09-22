#include "assetManager.h"

#include "Assets/model.hpp"

#include <memory>
#include <string>
#include <unordered_map>


namespace AssetManager
{

namespace
{

// ============================================================
// Persistent model storage
//
// AssetManager owns every Model stored here.
//
// SceneObject may safely keep a non-owning Model* as long as
// AssetManager outlives the SceneObjects using those models.
// ============================================================

std::unordered_map<
    std::string,
    std::unique_ptr<Model>
>
    g_models;

}


// ============================================================
// Load model
// ============================================================

Model& LoadModel(
    const std::string& path
)
{
    // ========================================================
    // Return cached model
    // ========================================================

    auto existingModel =
        g_models.find(
            path
        );


    if (
        existingModel !=
        g_models.end()
    )
    {
        return *existingModel->second;
    }


    // ========================================================
    // Load new model
    // ========================================================

    auto model =
        std::make_unique<Model>(
            path
        );


    Model& modelReference =
        *model;


    // ========================================================
    // AssetManager takes ownership
    // ========================================================

    g_models.emplace(
        path,
        std::move(
            model
        )
    );


    return modelReference;
}


// ============================================================
// Get model
// ============================================================

Model* GetModel(
    const std::string& path
)
{
    auto existingModel =
        g_models.find(
            path
        );


    if (
        existingModel ==
        g_models.end()
    )
    {
        return nullptr;
    }


    return existingModel->second.get();
}


// ============================================================
// Has model
// ============================================================

bool HasModel(
    const std::string& path
)
{
    return
        g_models.find(
            path
        ) !=
        g_models.end();
}


// ============================================================
// Clear models
// ============================================================

void ClearModels()
{
    g_models.clear();
}

}
