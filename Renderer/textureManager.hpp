#pragma once

#include "texture.hpp"
#include "textureHandle.hpp"
#include "textureTypes.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>


class TextureManager
{
public:

    static TextureManager& Get();


    TextureManager(
        const TextureManager&
    ) = delete;

    TextureManager& operator=(
        const TextureManager&
    ) = delete;


    [[nodiscard]]
    TextureHandle Load(
        const std::filesystem::path& path,
        const TextureLoadOptions& options = {}
    );


    [[nodiscard]]
    Texture* Resolve(
        TextureHandle handle
    );


    [[nodiscard]]
    const Texture* Resolve(
        TextureHandle handle
    ) const;


    [[nodiscard]]
    bool Bind(
        TextureHandle handle,
        std::uint32_t textureUnit
    ) const;


    [[nodiscard]]
    bool IsAlive(
        TextureHandle handle
    ) const;


    bool Unload(
        TextureHandle handle
    );


    void Clear();


    [[nodiscard]]
    std::size_t GetLoadedTextureCount() const;


private:

    TextureManager() = default;


    struct TextureSlot
    {
        std::unique_ptr<Texture> texture;

        std::string cacheKey;

        std::uint32_t generation =
            1;
    };


    [[nodiscard]]
    static std::string MakeCacheKey(
        const std::filesystem::path& path,
        const TextureLoadOptions& options
    );


    [[nodiscard]]
    TextureHandle Store(
        std::unique_ptr<Texture> texture,
        std::string cacheKey
    );


    std::vector<TextureSlot> slots;

    std::vector<std::uint32_t> freeSlotIndices;

    std::unordered_map<std::string, TextureHandle> cache;

    std::size_t loadedTextureCount =
        0;
};

