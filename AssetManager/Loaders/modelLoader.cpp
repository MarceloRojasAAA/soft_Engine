#include "modelLoader.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>


namespace AssetManager
{


// ============================================================
// Find all supported model files under a root directory
// ============================================================

std::vector<std::filesystem::path>
ModelLoader::findModelFiles(
    const std::filesystem::path& rootDirectory
)
{
    std::vector<std::filesystem::path> modelFiles;


    // ========================================================
    // Validate root directory
    // ========================================================

    if (
        !std::filesystem::exists(
            rootDirectory
        )
    )
    {
        std::cerr
            << "ERROR::MODEL_LOADER::ROOT_DIRECTORY_NOT_FOUND: "
            << rootDirectory.string()
            << std::endl;

        return modelFiles;
    }


    if (
        !std::filesystem::is_directory(
            rootDirectory
        )
    )
    {
        std::cerr
            << "ERROR::MODEL_LOADER::ROOT_PATH_NOT_DIRECTORY: "
            << rootDirectory.string()
            << std::endl;

        return modelFiles;
    }


    std::cout
        << "\n========================================"
        << std::endl;

    std::cout
        << "MODEL FILE DISCOVERY"
        << std::endl;

    std::cout
        << "Searching: "
        << rootDirectory.string()
        << std::endl;


    // ========================================================
    // Recursive directory scan
    // ========================================================

    try
    {
        for (
            const auto& entry :
            std::filesystem::recursive_directory_iterator(
                rootDirectory
            )
        )
        {
            if (!entry.is_regular_file())
            {
                continue;
            }


            const std::filesystem::path filePath =
                entry.path();


            if (
                !isSupportedModelFile(
                    filePath
                )
            )
            {
                continue;
            }


            const std::filesystem::path normalizedPath =
                filePath.lexically_normal();


            modelFiles.push_back(
                normalizedPath
            );


            std::cout
                << "[MODEL FOUND] "
                << normalizedPath.string()
                << std::endl;
        }
    }
    catch (
        const std::filesystem::filesystem_error& error
    )
    {
        std::cerr
            << "ERROR::MODEL_LOADER::FILESYSTEM_ERROR: "
            << error.what()
            << std::endl;
    }


    // Deterministic load order
    std::sort(
        modelFiles.begin(),
        modelFiles.end()
    );


    std::cout
        << "Total models found: "
        << modelFiles.size()
        << std::endl;

    std::cout
        << "========================================"
        << std::endl;


    return modelFiles;
}


// ============================================================
// Resolve one model and its related asset paths
// ============================================================

ModelAssetPaths
ModelLoader::resolveModelAssets(
    const std::filesystem::path& modelPath
)
{
    ModelAssetPaths assets{};


    // ========================================================
    // Normalize model path
    // ========================================================

    assets.modelPath =
        modelPath.lexically_normal();


    // ========================================================
    // Validate model file
    // ========================================================

    if (
        !std::filesystem::exists(
            assets.modelPath
        )
    )
    {
        throw std::runtime_error(
            "Model file does not exist: " +
            assets.modelPath.string()
        );
    }


    if (
        !std::filesystem::is_regular_file(
            assets.modelPath
        )
    )
    {
        throw std::runtime_error(
            "Model path is not a regular file: " +
            assets.modelPath.string()
        );
    }


    // ========================================================
    // Resolve model directory
    // ========================================================

    if (
        assets.modelPath.has_parent_path()
    )
    {
        assets.modelDirectory =
            assets.modelPath.parent_path();
    }
    else
    {
        assets.modelDirectory =
            std::filesystem::path(".");
    }


    assets.modelDirectory =
        assets.modelDirectory.lexically_normal();


    // ========================================================
    // Find textures folder
    // ========================================================

    assets.texturesDirectory =
        findTexturesDirectory(
            assets.modelDirectory
        );


    // ========================================================
    // Find individual PBR texture maps
    // ========================================================

    if (
        !assets.texturesDirectory.empty()
    )
    {
        assets.textures =
            findTexturePaths(
                assets.texturesDirectory
            );
    }


    // ========================================================
    // Debug output
    // ========================================================

    std::cout
        << "\n----------------------------------------"
        << std::endl;

    std::cout
        << "RESOLVED MODEL ASSETS"
        << std::endl;

    std::cout
        << "Model: "
        << assets.modelPath.string()
        << std::endl;

    std::cout
        << "Model directory: "
        << assets.modelDirectory.string()
        << std::endl;


    if (assets.texturesDirectory.empty())
    {
        std::cout
            << "Textures directory: NOT FOUND"
            << std::endl;
    }
    else
    {
        std::cout
            << "Textures directory: "
            << assets.texturesDirectory.string()
            << std::endl;
    }


    const auto printTexture =
        [](
            const std::string& name,
            const std::filesystem::path& path
        )
        {
            std::cout
                << name
                << ": ";

            if (path.empty())
            {
                std::cout
                    << "NOT FOUND";
            }
            else
            {
                std::cout
                    << path.string();
            }

            std::cout
                << std::endl;
        };


    printTexture(
        "BaseColor",
        assets.textures.baseColor
    );


    printTexture(
        "AO",
        assets.textures.ambientOcclusion
    );


    printTexture(
        "Metallic",
        assets.textures.metallic
    );


    printTexture(
        "Normal",
        assets.textures.normal
    );


    printTexture(
        "Roughness",
        assets.textures.roughness
    );


    std::cout
        << "----------------------------------------"
        << std::endl;


    return assets;
}


// ============================================================
// Find textures directory beside model file
//
// Expected:
//
// ModelFolder/
// ├── model.fbx
// └── textures/
// ============================================================

std::filesystem::path
ModelLoader::findTexturesDirectory(
    const std::filesystem::path& modelDirectory
)
{
    if (
        !std::filesystem::exists(
            modelDirectory
        ) ||
        !std::filesystem::is_directory(
            modelDirectory
        )
    )
    {
        return {};
    }


    // ========================================================
    // Exact expected directory first
    // ========================================================

    const std::filesystem::path expectedPath =
        modelDirectory /
        "textures";


    if (
        std::filesystem::exists(
            expectedPath
        ) &&
        std::filesystem::is_directory(
            expectedPath
        )
    )
    {
        return
            expectedPath.lexically_normal();
    }


    // ========================================================
    // Case-insensitive fallback
    //
    // Handles:
    // textures
    // Textures
    // TEXTURES
    // ========================================================

    try
    {
        for (
            const auto& entry :
            std::filesystem::directory_iterator(
                modelDirectory
            )
        )
        {
            if (!entry.is_directory())
            {
                continue;
            }


            const std::string directoryName =
                toLower(
                    entry.path()
                        .filename()
                        .string()
                );


            if (
                directoryName == "textures"
            )
            {
                return
                    entry.path()
                        .lexically_normal();
            }
        }
    }
    catch (
        const std::filesystem::filesystem_error& error
    )
    {
        std::cerr
            << "ERROR::MODEL_LOADER::TEXTURE_DIRECTORY_SCAN_FAILED: "
            << error.what()
            << std::endl;
    }


    return {};
}


// ============================================================
// Find all supported PBR texture maps
// ============================================================

ModelTexturePaths
ModelLoader::findTexturePaths(
    const std::filesystem::path& texturesDirectory
)
{
    ModelTexturePaths textures{};


    // ========================================================
    // Base Color
    // ========================================================

    textures.baseColor =
        findTextureByKeywords(
            texturesDirectory,
            {
                "basecolor",
                "base_color",
                "base-color",
                "albedo"
            }
        );


    // ========================================================
    // Ambient Occlusion
    // ========================================================

    textures.ambientOcclusion =
        findTextureByKeywords(
            texturesDirectory,
            {
                "ambientocclusion",
                "ambient_occlusion",
                "ambient-occlusion",
                "_ao",
                "-ao"
            }
        );


    // ========================================================
    // Metallic
    // ========================================================

    textures.metallic =
        findTextureByKeywords(
            texturesDirectory,
            {
                "metallic",
                "metalness"
            }
        );


    // ========================================================
    // Normal
    // ========================================================

    textures.normal =
        findTextureByKeywords(
            texturesDirectory,
            {
                "normal"
            }
        );


    // ========================================================
    // Roughness
    // ========================================================

    textures.roughness =
        findTextureByKeywords(
            texturesDirectory,
            {
                "roughness",
                "rough"
            }
        );


    return textures;
}


// ============================================================
// Search texture folder using keyword priority
// ============================================================

std::filesystem::path
ModelLoader::findTextureByKeywords(
    const std::filesystem::path& texturesDirectory,
    const std::initializer_list<std::string>& keywords
)
{
    // ========================================================
    // Validate directory
    // ========================================================

    if (
        texturesDirectory.empty() ||
        !std::filesystem::exists(
            texturesDirectory
        ) ||
        !std::filesystem::is_directory(
            texturesDirectory
        )
    )
    {
        return {};
    }


    std::vector<std::filesystem::path> textureFiles;


    // ========================================================
    // Gather all supported texture files
    // ========================================================

    try
    {
        for (
            const auto& entry :
            std::filesystem::directory_iterator(
                texturesDirectory
            )
        )
        {
            if (!entry.is_regular_file())
            {
                continue;
            }


            if (
                !isSupportedTextureFile(
                    entry.path()
                )
            )
            {
                continue;
            }


            textureFiles.push_back(
                entry.path()
                    .lexically_normal()
            );
        }
    }
    catch (
        const std::filesystem::filesystem_error& error
    )
    {
        std::cerr
            << "ERROR::MODEL_LOADER::TEXTURE_SCAN_FAILED: "
            << error.what()
            << std::endl;

        return {};
    }


    // Deterministic file ordering
    std::sort(
        textureFiles.begin(),
        textureFiles.end()
    );


    // ========================================================
    // Search keywords in priority order
    // ========================================================

    for (
        const std::string& keyword :
        keywords
    )
    {
        const std::string lowercaseKeyword =
            toLower(
                keyword
            );


        for (
            const std::filesystem::path& texturePath :
            textureFiles
        )
        {
            const std::string lowercaseFilename =
                toLower(
                    texturePath
                        .filename()
                        .string()
                );


            if (
                lowercaseFilename.find(
                    lowercaseKeyword
                ) != std::string::npos
            )
            {
                return texturePath;
            }
        }
    }


    return {};
}


// ============================================================
// Check supported model extension
// ============================================================

bool
ModelLoader::isSupportedModelFile(
    const std::filesystem::path& path
)
{
    const std::string extension =
        toLower(
            path.extension().string()
        );


    return
        extension == ".fbx"  ||
        extension == ".obj"  ||
        extension == ".dae"  ||
        extension == ".gltf" ||
        extension == ".glb";
}


// ============================================================
// Check supported texture extension
// ============================================================

bool
ModelLoader::isSupportedTextureFile(
    const std::filesystem::path& path
)
{
    const std::string extension =
        toLower(
            path.extension().string()
        );


    return
        extension == ".png"  ||
        extension == ".jpg"  ||
        extension == ".jpeg" ||
        extension == ".tga"  ||
        extension == ".bmp";
}


// ============================================================
// Convert string to lowercase
// ============================================================

std::string
ModelLoader::toLower(
    std::string value
)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char character)
        {
            return static_cast<char>(
                std::tolower(character)
            );
        }
    );


    return value;
}


} // namespace AssetManager
