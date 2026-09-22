#pragma once

#include <cstdint>
#include <limits>


struct TextureHandle
{
    static constexpr std::uint32_t InvalidIndex =
        std::numeric_limits<std::uint32_t>::max();

    std::uint32_t index =
        InvalidIndex;

    std::uint32_t generation =
        0;


    [[nodiscard]]
    constexpr bool IsValid() const noexcept
    {
        return
            index != InvalidIndex &&
            generation != 0;
    }


    constexpr explicit operator bool() const noexcept
    {
        return IsValid();
    }


    friend constexpr bool operator==(
        TextureHandle left,
        TextureHandle right
    ) noexcept
    {
        return
            left.index == right.index &&
            left.generation == right.generation;
    }


    friend constexpr bool operator!=(
        TextureHandle left,
        TextureHandle right
    ) noexcept
    {
        return !(left == right);
    }
};
