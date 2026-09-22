#ifndef SHADER_H
#define SHADER_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>


class Shader
{
public:
    uint32_t ID =
        0;

    std::vector<GLuint> compiledShaders;


    Shader();

    ~Shader();


    Shader(
        const Shader&
    ) = delete;

    Shader& operator=(
        const Shader&
    ) = delete;

    Shader(
        Shader&&
    ) = delete;

    Shader& operator=(
        Shader&&
    ) = delete;


    void use(
        const std::string& programName
    );


    [[nodiscard]]
    GLuint compileShader(
        GLenum shaderType,
        const char* code
    );


    [[nodiscard]]
    GLuint createShaderProgram(
        const std::vector<GLuint>& compiledShaders
    );


    void setBool(
        const std::string& name,
        bool value
    ) const;

    void setInt(
        const std::string& name,
        int value
    ) const;

    void setFloat(
        const std::string& name,
        float value
    ) const;

    void setVec3(
        const std::string& name,
        const glm::vec3& value
    ) const;

    void setMat4(
        const std::string& name,
        const glm::mat4& value
    ) const;


private:
    std::unordered_map<
        std::string,
        GLuint
    > programs;


    // One uniform-name cache per linked OpenGL program.
    mutable std::unordered_map<
        GLuint,
        std::unordered_map<
            std::string,
            GLint
        >
    > uniformLocationCache;


    [[nodiscard]]
    GLint getUniformLocation(
        const std::string& name
    ) const;


    void releasePrograms();
};

#endif
