#pragma once

#include <cstdint>
#include <filesystem>
#include <utility>


class Texture
{
public:

    Texture(
        std::filesystem::path path
    )
        :
        path(std::move(path))
    {
    }


    virtual ~Texture() = default;


    Texture(
        const Texture&
    ) = delete;

    Texture& operator=(
        const Texture&
    ) = delete;


    Texture(
        Texture&&
    ) noexcept = default;

    Texture& operator=(
        Texture&&
    ) noexcept = default;


    virtual void bindTexture(
        std::uint32_t textureUnit
    ) const = 0;


    [[nodiscard]]
    const std::filesystem::path&
    GetPath() const
    {
        return path;
    }


protected:
    std::filesystem::path path;
};
