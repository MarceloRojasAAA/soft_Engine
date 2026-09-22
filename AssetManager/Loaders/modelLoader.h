#ifndef MODEL_LOADER_H
#define MODEL_LOADER_H

#include <filesystem>
#include <initializer_list>
#include <string>
#include <vector>


namespace AssetManager
{

// ============================================================
// Resolved PBR texture paths
// ============================================================

struct ModelTexturePaths
{
    std::filesystem::path baseColor;
    std::filesystem::path ambientOcclusion;
    std::filesystem::path metallic;
    std::filesystem::path normal;
    std::filesystem::path roughness;


    [[nodiscard]]
    bool hasBaseColor() const
    {
        return !baseColor.empty();
    }


    [[nodiscard]]
    bool hasAmbientOcclusion() const
    {
        return !ambientOcclusion.empty();
    }


    [[nodiscard]]
    bool hasMetallic() const
    {
        return !metallic.empty();
    }


    [[nodiscard]]
    bool hasNormal() const
    {
        return !normal.empty();
    }


    [[nodiscard]]
    bool hasRoughness() const
    {
        return !roughness.empty();
    }
};


// ============================================================
// Complete resolved asset information for one model
// ============================================================

struct ModelAssetPaths
{
    std::filesystem::path modelPath;
    std::filesystem::path modelDirectory;
    std::filesystem::path texturesDirectory;

    ModelTexturePaths textures;
};


// ============================================================
// ModelLoader
//
// Filesystem responsibility only.
//
// It:
// - discovers model files
// - resolves model directories
// - finds textures folders
// - finds PBR texture map files
//
// It does NOT:
// - process Assimp meshes
// - create OpenGL textures
// - draw anything
// ============================================================

class ModelLoader
{

public:

    // Search a root directory for supported model files
    [[nodiscard]]
    static std::vector<std::filesystem::path>
    findModelFiles(
        const std::filesystem::path& rootDirectory
    );


    // Resolve one model and its associated texture paths
    [[nodiscard]]
    static ModelAssetPaths
    resolveModelAssets(
        const std::filesystem::path& modelPath
    );


private:

    [[nodiscard]]
    static std::filesystem::path
    findTexturesDirectory(
        const std::filesystem::path& modelDirectory
    );


    [[nodiscard]]
    static ModelTexturePaths
    findTexturePaths(
        const std::filesystem::path& texturesDirectory
    );


    [[nodiscard]]
    static std::filesystem::path
    findTextureByKeywords(
        const std::filesystem::path& texturesDirectory,
        const std::initializer_list<std::string>& keywords
    );


    [[nodiscard]]
    static bool
    isSupportedModelFile(
        const std::filesystem::path& path
    );


    [[nodiscard]]
    static bool
    isSupportedTextureFile(
        const std::filesystem::path& path
    );


    [[nodiscard]]
    static std::string
    toLower(
        std::string value
    );

};

} // namespace AssetManager

#endif
