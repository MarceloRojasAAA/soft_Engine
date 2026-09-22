#include "GL_backEnd.h"

#include <glad/glad.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

namespace OpenGLBackEnd
{
    bool Init()
    {
        const int gladLoaded =
            gladLoadGLLoader(
                reinterpret_cast<GLADloadproc>(
                    glfwGetProcAddress
                )
            );

        if (!gladLoaded)
        {
            std::cerr
                << "Failed to initialize GLAD."
                << std::endl;

            return false;
        }

        glEnable(GL_DEPTH_TEST);

        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);
        

        return true;
    }

    void beginFrame()
    {
        glClearColor(
            0.2f,
            0.3f,
            0.3f,
            1.0f
        );

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
    }
}
