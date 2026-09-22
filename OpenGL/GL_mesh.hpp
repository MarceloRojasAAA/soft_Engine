#ifndef GL_MESH_HPP
#define GL_MESH_HPP

#include <glad/glad.h>

#include <glm/glm.hpp>

#include <vector>


// ============================================================
// Vertex
//
// OpenGL attribute layout:
//
// 0 -> Position
// 1 -> Normal
// 2 -> TexCoords
// 3 -> Tangent
// 4 -> Bitangent
// ============================================================

struct Vertex
{
    glm::vec3 Position{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec3 Normal{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec2 TexCoords{
        0.0f,
        0.0f
    };

    glm::vec3 Tangent{
        0.0f,
        0.0f,
        0.0f
    };

    glm::vec3 Bitangent{
        0.0f,
        0.0f,
        0.0f
    };
};


// ============================================================
// Mesh
//
// Mesh owns geometry and OpenGL buffers.
//
// Model owns materials. TextureManager owns GPU textures, and
// materials refer to them through TextureHandle values.
// ============================================================

class Mesh
{

public:

    // ========================================================
    // Constructor
    // ========================================================

    Mesh(
        const std::vector<Vertex>& vertices,
        const std::vector<unsigned int>& indices,
        unsigned int materialIndex
    );


    // ========================================================
    // Destructor
    // ========================================================

    ~Mesh();


    // ========================================================
    // Disable copying
    // ========================================================

    Mesh(
        const Mesh&
    ) = delete;


    Mesh& operator=(
        const Mesh&
    ) = delete;


    // ========================================================
    // Move support
    // ========================================================

    Mesh(
        Mesh&& other
    ) noexcept;


    Mesh& operator=(
        Mesh&& other
    ) noexcept;


    // ========================================================
    // Draw geometry
    // ========================================================

    void Draw() const;


    // ========================================================
    // Read-only geometry access
    // ========================================================

    [[nodiscard]]
    const std::vector<Vertex>&
    GetVertices() const;


    [[nodiscard]]
    const std::vector<unsigned int>&
    GetIndices() const;


    // ========================================================
    // Material index access
    // ========================================================

    [[nodiscard]]
    unsigned int
    GetMaterialIndex() const;


private:

    // ========================================================
    // CPU-side geometry
    // ========================================================

    std::vector<Vertex> vertices;

    std::vector<unsigned int> indices;


    // ========================================================
    // Index into Model::materials
    // ========================================================

    unsigned int materialIndex =
        0;


    // ========================================================
    // OpenGL objects
    // ========================================================

    GLuint VAO =
        0;

    GLuint VBO =
        0;

    GLuint EBO =
        0;


    // ========================================================
    // Internal methods
    // ========================================================

    void setupMesh();

    void releaseOpenGLObjects();

};


#endif
