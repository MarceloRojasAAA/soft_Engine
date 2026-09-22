#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>


// Describes how a material uses a texture. This is deliberately
// separate from Texture, which only represents a GPU image resource.
enum class TextureType
{
    BaseColor,
    AmbientOcclusion,
    Metallic,
    Normal,
    Roughness,
    Emissive,
    Unknown
};


enum class TextureColorSpace
{
    Linear,
    SRGB
};


struct TextureLoadOptions
{
    TextureColorSpace colorSpace =
        TextureColorSpace::Linear;

    int maxDimension =
        2048;
};


// CPU-side decoded image data. It contains no OpenGL or Vulkan state.
struct TextureData
{
    std::filesystem::path path;

    int width =
        0;

    int height =
        0;

    int channels =
        0;

    TextureColorSpace colorSpace =
        TextureColorSpace::Linear;

    std::vector<std::uint8_t> pixels;
};

