#include "GL_viewport.h"

#include <glad/glad.h>

namespace OpenGLViewport
{
    void Init(
        int width,
        int height
    )
    {
        if (width <= 0 || height <= 0)
        {
            return;
        }

        glViewport(
            0,
            0,
            width,
            height
        );
    }
}
