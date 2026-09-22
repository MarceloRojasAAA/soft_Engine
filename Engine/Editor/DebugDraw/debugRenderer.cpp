#include "debugRenderer.hpp"

#include <glad/glad.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <iostream>
#include <vector>


namespace
{

// ============================================================
// OpenGL resources
// ============================================================

GLuint sphereVAO = 0;
GLuint sphereVBO = 0;

GLuint shaderProgram = 0;

GLsizei sphereVertexCount = 0;


// ============================================================
// Debug shader
// ============================================================

const char* vertexShaderSource = R"(

#version 330 core

layout(location = 0) in vec3 aPosition;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position =
        projection *
        view *
        model *
        vec4(aPosition, 1.0);
}

)";


const char* fragmentShaderSource = R"(

#version 330 core

out vec4 FragColor;

uniform vec3 debugColor;

void main()
{
    FragColor = vec4(
        debugColor,
        1.0
    );
}

)";


// ============================================================
// Shader compilation
// ============================================================

GLuint CompileShader(
    GLenum type,
    const char* source
)
{
    GLuint shader =
        glCreateShader(type);

    glShaderSource(
        shader,
        1,
        &source,
        nullptr
    );

    glCompileShader(shader);


    GLint success = 0;

    glGetShaderiv(
        shader,
        GL_COMPILE_STATUS,
        &success
    );


    if (!success)
    {
        char log[1024];

        glGetShaderInfoLog(
            shader,
            sizeof(log),
            nullptr,
            log
        );

        std::cerr
            << "DebugRenderer shader compilation failed:\n"
            << log
            << '\n';

        glDeleteShader(shader);

        return 0;
    }


    return shader;
}


bool CreateShaderProgram()
{
    GLuint vertexShader =
        CompileShader(
            GL_VERTEX_SHADER,
            vertexShaderSource
        );


    if (vertexShader == 0)
    {
        return false;
    }


    GLuint fragmentShader =
        CompileShader(
            GL_FRAGMENT_SHADER,
            fragmentShaderSource
        );


    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);

        return false;
    }


    shaderProgram =
        glCreateProgram();


    glAttachShader(
        shaderProgram,
        vertexShader
    );


    glAttachShader(
        shaderProgram,
        fragmentShader
    );


    glLinkProgram(shaderProgram);


    GLint success = 0;

    glGetProgramiv(
        shaderProgram,
        GL_LINK_STATUS,
        &success
    );


    if (!success)
    {
        char log[1024];

        glGetProgramInfoLog(
            shaderProgram,
            sizeof(log),
            nullptr,
            log
        );

        std::cerr
            << "DebugRenderer shader linking failed:\n"
            << log
            << '\n';


        glDeleteProgram(shaderProgram);

        shaderProgram = 0;
    }


    glDeleteShader(vertexShader);

    glDeleteShader(fragmentShader);


    return success == GL_TRUE;
}


// ============================================================
// Wire sphere generation
//
// We create three sets of circles:
//
// XY
// XZ
// YZ
//
// This gives us a simple editor-style wire sphere.
// ============================================================

void AddCircleXY(
    std::vector<glm::vec3>& vertices,
    int segments
)
{
    constexpr float PI =
        3.14159265359f;


    for (int i = 0; i < segments; ++i)
    {
        float angle0 =
            (
                static_cast<float>(i) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        float angle1 =
            (
                static_cast<float>(i + 1) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        vertices.emplace_back(
            std::cos(angle0),
            std::sin(angle0),
            0.0f
        );


        vertices.emplace_back(
            std::cos(angle1),
            std::sin(angle1),
            0.0f
        );
    }
}


void AddCircleXZ(
    std::vector<glm::vec3>& vertices,
    int segments
)
{
    constexpr float PI =
        3.14159265359f;


    for (int i = 0; i < segments; ++i)
    {
        float angle0 =
            (
                static_cast<float>(i) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        float angle1 =
            (
                static_cast<float>(i + 1) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        vertices.emplace_back(
            std::cos(angle0),
            0.0f,
            std::sin(angle0)
        );


        vertices.emplace_back(
            std::cos(angle1),
            0.0f,
            std::sin(angle1)
        );
    }
}


void AddCircleYZ(
    std::vector<glm::vec3>& vertices,
    int segments
)
{
    constexpr float PI =
        3.14159265359f;


    for (int i = 0; i < segments; ++i)
    {
        float angle0 =
            (
                static_cast<float>(i) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        float angle1 =
            (
                static_cast<float>(i + 1) /
                static_cast<float>(segments)
            )
            *
            PI *
            2.0f;


        vertices.emplace_back(
            0.0f,
            std::cos(angle0),
            std::sin(angle0)
        );


        vertices.emplace_back(
            0.0f,
            std::cos(angle1),
            std::sin(angle1)
        );
    }
}


void CreateSphereMesh()
{
    constexpr int SEGMENTS = 32;


    std::vector<glm::vec3> vertices;


    AddCircleXY(
        vertices,
        SEGMENTS
    );


    AddCircleXZ(
        vertices,
        SEGMENTS
    );


    AddCircleYZ(
        vertices,
        SEGMENTS
    );


    sphereVertexCount =
        static_cast<GLsizei>(
            vertices.size()
        );


    glGenVertexArrays(
        1,
        &sphereVAO
    );


    glGenBuffers(
        1,
        &sphereVBO
    );


    glBindVertexArray(
        sphereVAO
    );


    glBindBuffer(
        GL_ARRAY_BUFFER,
        sphereVBO
    );


    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() *
            sizeof(glm::vec3),
        vertices.data(),
        GL_STATIC_DRAW
    );


    glEnableVertexAttribArray(
        0
    );


    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        nullptr
    );


    glBindVertexArray(
        0
    );


    glBindBuffer(
        GL_ARRAY_BUFFER,
        0
    );
}

}


// ============================================================
// Initialization
// ============================================================

bool DebugRenderer::Init()
{
    if (!CreateShaderProgram())
    {
        return false;
    }


    CreateSphereMesh();


    return true;
}


// ============================================================
// Shutdown
// ============================================================

void DebugRenderer::Shutdown()
{
    if (sphereVBO != 0)
    {
        glDeleteBuffers(
            1,
            &sphereVBO
        );

        sphereVBO = 0;
    }


    if (sphereVAO != 0)
    {
        glDeleteVertexArrays(
            1,
            &sphereVAO
        );

        sphereVAO = 0;
    }


    if (shaderProgram != 0)
    {
        glDeleteProgram(
            shaderProgram
        );

        shaderProgram = 0;
    }


    sphereVertexCount = 0;
}


// ============================================================
// Draw wire sphere
// ============================================================

void DebugRenderer::DrawSphere(
    const glm::vec3& position,
    float radius,
    const glm::vec3& color,
    const glm::mat4& view,
    const glm::mat4& projection
)
{
    if (
        sphereVAO == 0 ||
        shaderProgram == 0
    )
    {
        return;
    }


    glm::mat4 model =
        glm::mat4(
            1.0f
        );


    model =
        glm::translate(
            model,
            position
        );


    model =
        glm::scale(
            model,
            glm::vec3(
                radius
            )
        );


    glUseProgram(
        shaderProgram
    );


    // ========================================================
    // Model
    // ========================================================

    GLint modelLocation =
        glGetUniformLocation(
            shaderProgram,
            "model"
        );


    glUniformMatrix4fv(
        modelLocation,
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );


    // ========================================================
    // View
    // ========================================================

    GLint viewLocation =
        glGetUniformLocation(
            shaderProgram,
            "view"
        );


    glUniformMatrix4fv(
        viewLocation,
        1,
        GL_FALSE,
        glm::value_ptr(view)
    );


    // ========================================================
    // Projection
    // ========================================================

    GLint projectionLocation =
        glGetUniformLocation(
            shaderProgram,
            "projection"
        );


    glUniformMatrix4fv(
        projectionLocation,
        1,
        GL_FALSE,
        glm::value_ptr(projection)
    );


    // ========================================================
    // Color
    // ========================================================

    GLint colorLocation =
        glGetUniformLocation(
            shaderProgram,
            "debugColor"
        );


    glUniform3fv(
        colorLocation,
        1,
        glm::value_ptr(color)
    );


    // ========================================================
    // Draw
    // ========================================================

    glBindVertexArray(
        sphereVAO
    );


    glDrawArrays(
        GL_LINES,
        0,
        sphereVertexCount
    );


    glBindVertexArray(
        0
    );


    glUseProgram(
        0
    );
}
