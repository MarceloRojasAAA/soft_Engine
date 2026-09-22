#pragma once

#include "../Renderer/texture.hpp"
#include "../Renderer/textureTypes.hpp"

#include <glad/glad.h>

#include <cstdint>


class GLTexture final :
    public Texture
{
public:

    explicit GLTexture(
        const TextureData& textureData
    );


    ~GLTexture() override;


    GLTexture(
        const GLTexture&
    ) = delete;


    GLTexture& operator=(
        const GLTexture&
    ) = delete;


    GLTexture(
        GLTexture&& other
    ) noexcept;


    GLTexture& operator=(
        GLTexture&& other
    ) noexcept;


    void bindTexture(
        std::uint32_t textureUnit
    ) const override;


    [[nodiscard]]
    GLuint GetID() const;


private:

    GLuint id =
        0;
};
