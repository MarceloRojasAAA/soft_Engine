#pragma once

#include <string>


class Model;


namespace AssetManager
{

// ============================================================
// Load model
//
// Loads the model if it is not already cached.
//
// If the model already exists, returns the existing model.
// ============================================================

Model& LoadModel(
    const std::string& path
);


// ============================================================
// Get model
//
// Returns an already loaded model.
//
// Returns nullptr if the model has not been loaded.
// ============================================================

Model* GetModel(
    const std::string& path
);


// ============================================================
// Has model
// ============================================================

bool HasModel(
    const std::string& path
);


// ============================================================
// Clear models
//
// Destroys all cached models.
// Call before the rendering backend/context is destroyed if
// Model destruction releases GPU resources.
// ============================================================

void ClearModels();

}
