#include "GL_shader.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

#include <glm/gtc/type_ptr.hpp>


// ============================================================
// Constructor
// ============================================================

Shader::Shader()
{
    static const std::unordered_map<
        std::string,
        GLenum
    > shaderTypeMap =
    {
        { ".vert", GL_VERTEX_SHADER },
        { ".frag", GL_FRAGMENT_SHADER },
        { ".geom", GL_GEOMETRY_SHADER },
        { ".tesc", GL_TESS_CONTROL_SHADER },
        { ".tese", GL_TESS_EVALUATION_SHADER },
        { ".comp", GL_COMPUTE_SHADER }
    };


    std::unordered_map<
        std::string,
        std::unordered_map<
            GLenum,
            std::string
        >
    > shaderSources;


    const std::filesystem::path shaderDirectory =
        "../src/shaders";


    if (
        !std::filesystem::exists(
            shaderDirectory
        ) ||
        !std::filesystem::is_directory(
            shaderDirectory
        )
    )
    {
        std::cerr
            << "ERROR::SHADER::DIRECTORY_NOT_FOUND: "
            << shaderDirectory
            << std::endl;


        return;
    }


    // ========================================================
    // Load shader source files
    // ========================================================

    for (
        const std::filesystem::directory_entry& entry :
        std::filesystem::directory_iterator(
            shaderDirectory
        )
    )
    {
        if (
            !entry.is_regular_file()
        )
        {
            continue;
        }


        const std::filesystem::path filePath =
            entry.path();


        const std::string extension =
            filePath.extension().string();


        const std::string programName =
            filePath.stem().string();


        if (
            !shaderTypeMap.contains(
                extension
            )
        )
        {
            continue;
        }


        std::ifstream shaderFile(
            filePath
        );


        if (
            !shaderFile.is_open()
        )
        {
            std::cerr
                << "ERROR::SHADER::FAILED_TO_OPEN_FILE: "
                << filePath
                << std::endl;


            continue;
        }


        std::stringstream shaderStream;

        shaderStream
            << shaderFile.rdbuf();


        shaderSources[
            programName
        ][
            shaderTypeMap.at(
                extension
            )
        ] =
            shaderStream.str();
    }


    // ========================================================
    // Compile and link programs
    // ========================================================

    for (
        const auto& [programName, shaderStages] :
        shaderSources
    )
    {
        std::vector<GLuint> stageHandles;

        stageHandles.reserve(
            shaderStages.size()
        );


        for (
            const auto& [shaderType, source] :
            shaderStages
        )
        {
            const GLuint shaderHandle =
                compileShader(
                    shaderType,
                    source.c_str()
                );


            if (
                shaderHandle != 0
            )
            {
                stageHandles.push_back(
                    shaderHandle
                );
            }
        }


        if (
            stageHandles.empty()
        )
        {
            std::cerr
                << "ERROR::SHADER::NO_VALID_SHADERS: "
                << programName
                << std::endl;


            continue;
        }


        const GLuint programID =
            createShaderProgram(
                stageHandles
            );


        if (
            programID == 0
        )
        {
            continue;
        }


        programs[
            programName
        ] =
            programID;


        std::cout
            << "Loaded shader program: "
            << programName
            << std::endl;
    }
}


// ============================================================
// Destructor
// ============================================================

Shader::~Shader()
{
    releasePrograms();
}


// ============================================================
// Compile one shader stage
// ============================================================

GLuint Shader::compileShader(
    GLenum shaderType,
    const char* code
)
{
    if (
        code == nullptr
    )
    {
        return 0;
    }


    const GLuint shaderHandle =
        glCreateShader(
            shaderType
        );


    glShaderSource(
        shaderHandle,
        1,
        &code,
        nullptr
    );


    glCompileShader(
        shaderHandle
    );


    GLint success =
        GL_FALSE;


    glGetShaderiv(
        shaderHandle,
        GL_COMPILE_STATUS,
        &success
    );


    if (
        success == GL_FALSE
    )
    {
        char infoLog[1024]{};


        glGetShaderInfoLog(
            shaderHandle,
            sizeof(infoLog),
            nullptr,
            infoLog
        );


        std::cerr
            << "ERROR::SHADER::COMPILATION_FAILED\n"
            << infoLog
            << std::endl;


        glDeleteShader(
            shaderHandle
        );


        return 0;
    }


    return shaderHandle;
}


// ============================================================
// Link shader program
// ============================================================

GLuint Shader::createShaderProgram(
    const std::vector<GLuint>& stageHandles
)
{
    const GLuint programID =
        glCreateProgram();


    for (
        const GLuint shaderHandle :
        stageHandles
    )
    {
        glAttachShader(
            programID,
            shaderHandle
        );
    }


    glLinkProgram(
        programID
    );


    GLint success =
        GL_FALSE;


    glGetProgramiv(
        programID,
        GL_LINK_STATUS,
        &success
    );


    if (
        success == GL_FALSE
    )
    {
        char infoLog[1024]{};


        glGetProgramInfoLog(
            programID,
            sizeof(infoLog),
            nullptr,
            infoLog
        );


        std::cerr
            << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
            << infoLog
            << std::endl;
    }


    for (
        const GLuint shaderHandle :
        stageHandles
    )
    {
        glDetachShader(
            programID,
            shaderHandle
        );


        glDeleteShader(
            shaderHandle
        );
    }


    if (
        success == GL_FALSE
    )
    {
        glDeleteProgram(
            programID
        );


        return 0;
    }


    return programID;
}


// ============================================================
// Activate program
// ============================================================

void Shader::use(
    const std::string& programName
)
{
    const auto program =
        programs.find(
            programName
        );


    if (
        program == programs.end()
    )
    {
        std::cerr
            << "ERROR::SHADER::PROGRAM_NOT_FOUND: "
            << programName
            << std::endl;


        ID =
            0;


        return;
    }


    ID =
        program->second;


    // Always restore the program because ImGui or another renderer may
    // have changed GL_CURRENT_PROGRAM since the previous frame.
    glUseProgram(
        ID
    );
}


// ============================================================
// Cached uniform lookup
// ============================================================

GLint Shader::getUniformLocation(
    const std::string& name
) const
{
    if (
        ID == 0
    )
    {
        return -1;
    }


    auto& programCache =
        uniformLocationCache[
            ID
        ];


    const auto cachedLocation =
        programCache.find(
            name
        );


    if (
        cachedLocation != programCache.end()
    )
    {
        return cachedLocation->second;
    }


    const GLint location =
        glGetUniformLocation(
            ID,
            name.c_str()
        );


    programCache.emplace(
        name,
        location
    );


    return location;
}


// ============================================================
// Uniform setters
// ============================================================

void Shader::setBool(
    const std::string& name,
    bool value
) const
{
    const GLint location =
        getUniformLocation(
            name
        );


    if (
        location == -1
    )
    {
        return;
    }


    glUniform1i(
        location,
        value
            ? 1
            : 0
    );
}


void Shader::setInt(
    const std::string& name,
    int value
) const
{
    const GLint location =
        getUniformLocation(
            name
        );


    if (
        location == -1
    )
    {
        return;
    }


    glUniform1i(
        location,
        value
    );
}


void Shader::setFloat(
    const std::string& name,
    float value
) const
{
    const GLint location =
        getUniformLocation(
            name
        );


    if (
        location == -1
    )
    {
        return;
    }


    glUniform1f(
        location,
        value
    );
}


void Shader::setVec3(
    const std::string& name,
    const glm::vec3& value
) const
{
    const GLint location =
        getUniformLocation(
            name
        );


    if (
        location == -1
    )
    {
        return;
    }


    glUniform3fv(
        location,
        1,
        glm::value_ptr(
            value
        )
    );
}


void Shader::setMat4(
    const std::string& name,
    const glm::mat4& value
) const
{
    const GLint location =
        getUniformLocation(
            name
        );


    if (
        location == -1
    )
    {
        return;
    }


    glUniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        glm::value_ptr(
            value
        )
    );
}


// ============================================================
// Release linked programs
// ============================================================

void Shader::releasePrograms()
{
    for (
        auto& [programName, programID] :
        programs
    )
    {
        static_cast<void>(
            programName
        );


        if (
            programID == 0
        )
        {
            continue;
        }


        glDeleteProgram(
            programID
        );


        programID =
            0;
    }


    programs.clear();

    uniformLocationCache.clear();

    ID =
        0;
}
