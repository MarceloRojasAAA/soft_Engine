#include "textureLoader.hpp"

#include <stb_image.h>

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include <stb_image_resize2.h>

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>


namespace AssetManager::TextureLoader
{

TextureData Load(
    const std::filesystem::path& path,
    const TextureLoadOptions& options
)
{
    TextureData output{};


    if (
        path.empty()
    )
    {
        return output;
    }


    const std::filesystem::path normalizedPath =
        path.lexically_normal();


    std::error_code fileError;


    if (
        !std::filesystem::exists(
            normalizedPath,
            fileError
        ) ||
        !std::filesystem::is_regular_file(
            normalizedPath,
            fileError
        )
    )
    {
        std::cerr
            << "ERROR::TEXTURE_LOADER::INVALID_FILE: "
            << normalizedPath.string()
            << std::endl;

        return output;
    }


    int width =
        0;

    int height =
        0;

    int channels =
        0;


    unsigned char* data =
        stbi_load(
            normalizedPath.string().c_str(),
            &width,
            &height,
            &channels,
            0
        );


    if (
        data == nullptr ||
        width <= 0 ||
        height <= 0 ||
        channels <= 0
    )
    {
        std::cerr
            << "ERROR::TEXTURE_LOADER::STBI_LOAD_FAILED: "
            << normalizedPath.string()
            << std::endl;


        if (
            data != nullptr
        )
        {
            stbi_image_free(
                data
            );
        }


        return output;
    }


    stbir_pixel_layout pixelLayout =
        STBIR_RGB;


    switch (
        channels
    )
    {
        case 1:
        {
            pixelLayout =
                STBIR_1CHANNEL;

            break;
        }


        case 2:
        {
            pixelLayout =
                STBIR_2CHANNEL;

            break;
        }


        case 3:
        {
            pixelLayout =
                STBIR_RGB;

            break;
        }


        case 4:
        {
            pixelLayout =
                STBIR_RGBA;

            break;
        }


        default:
        {
            std::cerr
                << "ERROR::TEXTURE_LOADER::UNSUPPORTED_CHANNEL_COUNT: "
                << channels
                << " FILE: "
                << normalizedPath.string()
                << std::endl;


            stbi_image_free(
                data
            );


            return output;
        }
    }


    int finalWidth =
        width;

    int finalHeight =
        height;


    const unsigned char* finalPixels =
        data;


    std::vector<unsigned char> resizedPixels;


    if (
        options.maxDimension > 0 &&
        (
            width > options.maxDimension ||
            height > options.maxDimension
        )
    )
    {
        const float widthScale =
            static_cast<float>(
                options.maxDimension
            ) /
            static_cast<float>(
                width
            );


        const float heightScale =
            static_cast<float>(
                options.maxDimension
            ) /
            static_cast<float>(
                height
            );


        const float resizeScale =
            std::min(
                widthScale,
                heightScale
            );


        finalWidth =
            std::max(
                1,
                static_cast<int>(
                    static_cast<float>(
                        width
                    ) *
                    resizeScale
                )
            );


        finalHeight =
            std::max(
                1,
                static_cast<int>(
                    static_cast<float>(
                        height
                    ) *
                    resizeScale
                )
            );


        const std::size_t resizedByteCount =
            static_cast<std::size_t>(
                finalWidth
            ) *
            static_cast<std::size_t>(
                finalHeight
            ) *
            static_cast<std::size_t>(
                channels
            );


        resizedPixels.resize(
            resizedByteCount
        );


        unsigned char* resizeResult =
            stbir_resize_uint8_linear(
                data,
                width,
                height,
                0,
                resizedPixels.data(),
                finalWidth,
                finalHeight,
                0,
                pixelLayout
            );


        if (
            resizeResult == nullptr
        )
        {
            std::cerr
                << "ERROR::TEXTURE_LOADER::RESIZE_FAILED: "
                << normalizedPath.string()
                << std::endl;


            stbi_image_free(
                data
            );


            return output;
        }


        finalPixels =
            resizedPixels.data();


        std::cout
            << "TEXTURE_LOADER::RESIZED: "
            << normalizedPath.filename().string()
            << " "
            << width
            << "x"
            << height
            << " -> "
            << finalWidth
            << "x"
            << finalHeight
            << std::endl;
    }


    const std::size_t finalByteCount =
        static_cast<std::size_t>(
            finalWidth
        ) *
        static_cast<std::size_t>(
            finalHeight
        ) *
        static_cast<std::size_t>(
            channels
        );


    output.path =
        normalizedPath;

    output.width =
        finalWidth;

    output.height =
        finalHeight;

    output.channels =
        channels;

    output.colorSpace =
        options.colorSpace;


    output.pixels.assign(
        finalPixels,
        finalPixels + finalByteCount
    );


    stbi_image_free(
        data
    );


    return output;
}

}

