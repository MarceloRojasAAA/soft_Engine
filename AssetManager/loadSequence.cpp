#include "loadSequence.h"

#include "Loaders/modelLoader.h"

// Adjust this include path to wherever your Model class lives
#include "Assets/model.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <vector>


namespace AssetManager
{

std::vector<std::unique_ptr<Model>>
LoadSequence::loadModels(
    const std::filesystem::path& modelsRoot
)
{
    std::vector<std::unique_ptr<Model>> loadedModels;


    std::cout
        << "\n========================================"
        << std::endl;

    std::cout
        << "LOAD SEQUENCE STARTED"
        << std::endl;

    std::cout
        << "Models root: "
        << modelsRoot.string()
        << std::endl;

    std::cout
        << "========================================"
        << std::endl;


    // ========================================================
    // STEP 1:
    // Filesystem layer discovers model files
    // ========================================================

    const std::vector<std::filesystem::path> modelFiles =
        ModelLoader::findModelFiles(
            modelsRoot
        );


    if (modelFiles.empty())
    {
        std::cout
            << "LOAD_SEQUENCE::NO_MODELS_FOUND"
            << std::endl;

        return loadedModels;
    }


    // Reserve memory so the unique_ptr container does not
    // repeatedly reallocate while loading.
    loadedModels.reserve(
        modelFiles.size()
    );


    // ========================================================
    // STEP 2:
    // Every discovered model file is handed to Model
    //
    // Model coordinates imported meshes and runtime materials.
    // ModelImporter handles Assimp conversion, while
    // MaterialBuilder and TextureManager build texture resources.
    //
    // ModelLoader handles:
    // - filesystem paths
    // - textures folder
    // - PBR texture filenames
    // ========================================================

    for (
        const std::filesystem::path& modelPath :
        modelFiles
    )
    {
        std::cout
            << "\n[LOAD SEQUENCE] Loading model:"
            << std::endl;

        std::cout
            << modelPath.string()
            << std::endl;


        try
        {
            std::unique_ptr<Model> model =
                std::make_unique<Model>(
                    modelPath.string()
                );


            loadedModels.push_back(
                std::move(model)
            );


            std::cout
                << "[LOAD SEQUENCE] Model loaded successfully"
                << std::endl;
        }
        catch (
            const std::exception& error
        )
        {
            std::cerr
                << "[LOAD SEQUENCE] Failed to load model: "
                << modelPath.string()
                << std::endl;

            std::cerr
                << "Reason: "
                << error.what()
                << std::endl;
        }
    }


    // ========================================================
    // STEP 3:
    // Final report
    // ========================================================

    std::cout
        << "\n========================================"
        << std::endl;

    std::cout
        << "LOAD SEQUENCE COMPLETE"
        << std::endl;

    std::cout
        << "Discovered models: "
        << modelFiles.size()
        << std::endl;

    std::cout
        << "Successfully loaded models: "
        << loadedModels.size()
        << std::endl;

    std::cout
        << "========================================"
        << std::endl;


    return loadedModels;
}

} // namespace AssetManager
