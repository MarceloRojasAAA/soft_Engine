#include "textureManager.hpp"

#include "../AssetManager/Loaders/textureLoader.hpp"
#include "../OpenGL/GL_texture.hpp"

#include <limits>
#include <system_error>
#include <utility>


TextureManager& TextureManager::Get()
{
    static TextureManager instance;

    return instance;
}


TextureHandle TextureManager::Load(
    const std::filesystem::path& path,
    const TextureLoadOptions& options
)
{
    if (
        path.empty()
    )
    {
        return {};
    }


    const std::string cacheKey =
        MakeCacheKey(
            path,
            options
        );


    const auto cached =
        cache.find(
            cacheKey
        );


    if (
        cached != cache.end()
    )
    {
        if (
            IsAlive(
                cached->second
            )
        )
        {
            return cached->second;
        }


        cache.erase(
            cached
        );
    }


    TextureData textureData =
        AssetManager::TextureLoader::Load(
            path,
            options
        );


    if (
        textureData.pixels.empty() ||
        textureData.width <= 0 ||
        textureData.height <= 0 ||
        textureData.channels <= 0
    )
    {
        return {};
    }


    // OpenGL is currently the engine's only active backend. When the
    // backend selector is added, this construction moves into a small
    // renderer texture factory without changing TextureHandle users.
    std::unique_ptr<GLTexture> glTexture =
        std::make_unique<GLTexture>(
            textureData
        );


    if (
        glTexture->GetID() == 0
    )
    {
        return {};
    }


    return Store(
        std::move(
            glTexture
        ),
        cacheKey
    );
}


Texture* TextureManager::Resolve(
    TextureHandle handle
)
{
    if (
        !IsAlive(
            handle
        )
    )
    {
        return nullptr;
    }


    return slots[
        handle.index
    ].texture.get();
}


const Texture* TextureManager::Resolve(
    TextureHandle handle
) const
{
    if (
        !IsAlive(
            handle
        )
    )
    {
        return nullptr;
    }


    return slots[
        handle.index
    ].texture.get();
}


bool TextureManager::Bind(
    TextureHandle handle,
    std::uint32_t textureUnit
) const
{
    const Texture* texture =
        Resolve(
            handle
        );


    if (
        texture == nullptr
    )
    {
        return false;
    }


    texture->bindTexture(
        textureUnit
    );


    return true;
}


bool TextureManager::IsAlive(
    TextureHandle handle
) const
{
    if (
        !handle.IsValid() ||
        handle.index >= slots.size()
    )
    {
        return false;
    }


    const TextureSlot& slot =
        slots[
            handle.index
        ];


    return
        slot.texture != nullptr &&
        slot.generation == handle.generation;
}


bool TextureManager::Unload(
    TextureHandle handle
)
{
    if (
        !IsAlive(
            handle
        )
    )
    {
        return false;
    }


    TextureSlot& slot =
        slots[
            handle.index
        ];


    const auto cached =
        cache.find(
            slot.cacheKey
        );


    if (
        cached != cache.end() &&
        cached->second == handle
    )
    {
        cache.erase(
            cached
        );
    }


    slot.texture.reset();

    slot.cacheKey.clear();

    ++slot.generation;


    if (
        slot.generation == 0
    )
    {
        slot.generation =
            1;
    }


    freeSlotIndices.push_back(
        handle.index
    );


    --loadedTextureCount;


    return true;
}


void TextureManager::Clear()
{
    cache.clear();

    freeSlotIndices.clear();

    freeSlotIndices.reserve(
        slots.size()
    );


    for (
        std::uint32_t index = 0;
        index < slots.size();
        ++index
    )
    {
        TextureSlot& slot =
            slots[
                index
            ];


        slot.texture.reset();

        slot.cacheKey.clear();

        ++slot.generation;


        if (
            slot.generation == 0
        )
        {
            slot.generation =
                1;
        }


        freeSlotIndices.push_back(
            index
        );
    }


    loadedTextureCount =
        0;
}


std::size_t TextureManager::GetLoadedTextureCount() const
{
    return loadedTextureCount;
}


std::string TextureManager::MakeCacheKey(
    const std::filesystem::path& path,
    const TextureLoadOptions& options
)
{
    std::error_code pathError;


    const std::filesystem::path absolutePath =
        std::filesystem::absolute(
            path,
            pathError
        );


    const std::filesystem::path normalizedPath =
        (
            pathError
                ? path
                : absolutePath
        ).lexically_normal();


    return
        normalizedPath.generic_string() +
        (
            options.colorSpace == TextureColorSpace::SRGB
                ? "|srgb|"
                : "|linear|"
        ) +
        std::to_string(
            options.maxDimension
        );
}


TextureHandle TextureManager::Store(
    std::unique_ptr<Texture> texture,
    std::string cacheKey
)
{
    std::uint32_t index =
        0;


    if (
        freeSlotIndices.empty()
    )
    {
        index =
            static_cast<std::uint32_t>(
                slots.size()
            );


        slots.emplace_back();
    }
    else
    {
        index =
            freeSlotIndices.back();

        freeSlotIndices.pop_back();
    }


    TextureSlot& slot =
        slots[
            index
        ];


    slot.texture =
        std::move(
            texture
        );

    slot.cacheKey =
        std::move(
            cacheKey
        );


    const TextureHandle handle{
        index,
        slot.generation
    };


    cache.emplace(
        slot.cacheKey,
        handle
    );


    ++loadedTextureCount;


    return handle;
}

