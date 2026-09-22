#include "GL_texture.hpp"

#include <utility>


GLTexture::GLTexture(
    const TextureData& textureData
)
    :
    Texture(
        textureData.path
    )
{
    if (
        textureData.width <= 0 ||
        textureData.height <= 0 ||
        textureData.channels <= 0 ||
        textureData.pixels.empty()
    )
    {
        return;
    }


    GLenum dataFormat =
        GL_RGBA;

    GLenum internalFormat =
        GL_RGBA8;


    switch (
        textureData.channels
    )
    {
        case 1:
        {
            dataFormat =
                GL_RED;

            internalFormat =
                GL_R8;

            break;
        }


        case 2:
        {
            dataFormat =
                GL_RG;

            internalFormat =
                GL_RG8;

            break;
        }


        case 3:
        {
            dataFormat =
                GL_RGB;

            internalFormat =
                textureData.colorSpace == TextureColorSpace::SRGB
                    ? GL_SRGB8
                    : GL_RGB8;

            break;
        }


        case 4:
        {
            dataFormat =
                GL_RGBA;

            internalFormat =
                textureData.colorSpace == TextureColorSpace::SRGB
                    ? GL_SRGB8_ALPHA8
                    : GL_RGBA8;

            break;
        }


        default:
        {
            return;
        }
    }


    glGenTextures(
        1,
        &id
    );


    if (
        id == 0
    )
    {
        return;
    }


    glBindTexture(
        GL_TEXTURE_2D,
        id
    );


    glPixelStorei(
        GL_UNPACK_ALIGNMENT,
        1
    );


    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        static_cast<GLint>(
            internalFormat
        ),
        textureData.width,
        textureData.height,
        0,
        dataFormat,
        GL_UNSIGNED_BYTE,
        textureData.pixels.data()
    );


    glGenerateMipmap(
        GL_TEXTURE_2D
    );


    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT
    );


    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT
    );


    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );


    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );


    glPixelStorei(
        GL_UNPACK_ALIGNMENT,
        4
    );


    glBindTexture(
        GL_TEXTURE_2D,
        0
    );
}


GLTexture::~GLTexture()
{
    if (
        id != 0
    )
    {
        glDeleteTextures(
            1,
            &id
        );

        id =
            0;
    }
}


GLTexture::GLTexture(
    GLTexture&& other
) noexcept
    :
    Texture(
        std::move(
            other
        )
    ),
    id(
        std::exchange(
            other.id,
            0
        )
    )
{
}


GLTexture& GLTexture::operator=(
    GLTexture&& other
) noexcept
{
    if (
        this == &other
    )
    {
        return *this;
    }


    if (
        id != 0
    )
    {
        glDeleteTextures(
            1,
            &id
        );
    }


    Texture::operator=(
        std::move(
            other
        )
    );


    id =
        std::exchange(
            other.id,
            0
        );


    return *this;
}


void GLTexture::bindTexture(
    std::uint32_t textureUnit
) const
{
    if (
        id == 0
    )
    {
        return;
    }


    glActiveTexture(
        GL_TEXTURE0 +
        static_cast<GLenum>(
            textureUnit
        )
    );


    glBindTexture(
        GL_TEXTURE_2D,
        id
    );
}


GLuint GLTexture::GetID() const
{
    return id;
}
