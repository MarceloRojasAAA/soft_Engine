#include "GL_mesh.hpp"

#include <cstddef>
#include <iostream>
#include <utility>


// ============================================================
// Constructor
// ============================================================

Mesh::Mesh(
    const std::vector<Vertex>& vertices,
    const std::vector<unsigned int>& indices,
    unsigned int materialIndex
)
    : vertices(
        vertices
    ),
      indices(
        indices
    ),
      materialIndex(
        materialIndex
    )
{
    setupMesh();
}


// ============================================================
// Destructor
// ============================================================

Mesh::~Mesh()
{
    releaseOpenGLObjects();
}


// ============================================================
// Move constructor
// ============================================================

Mesh::Mesh(
    Mesh&& other
) noexcept
    : vertices(
        std::move(
            other.vertices
        )
    ),
      indices(
        std::move(
            other.indices
        )
    ),
      materialIndex(
        other.materialIndex
    ),
      VAO(
        other.VAO
    ),
      VBO(
        other.VBO
    ),
      EBO(
        other.EBO
    )
{
    other.materialIndex =
        0;

    other.VAO =
        0;

    other.VBO =
        0;

    other.EBO =
        0;
}


// ============================================================
// Move assignment
// ============================================================

Mesh& Mesh::operator=(
    Mesh&& other
) noexcept
{
    if (
        this == &other
    )
    {
        return *this;
    }


    releaseOpenGLObjects();


    vertices =
        std::move(
            other.vertices
        );


    indices =
        std::move(
            other.indices
        );


    materialIndex =
        other.materialIndex;


    VAO =
        other.VAO;


    VBO =
        other.VBO;


    EBO =
        other.EBO;


    other.materialIndex =
        0;

    other.VAO =
        0;

    other.VBO =
        0;

    other.EBO =
        0;


    return *this;
}


// ============================================================
// Vertex access
// ============================================================

const std::vector<Vertex>&
Mesh::GetVertices() const
{
    return vertices;
}


// ============================================================
// Index access
// ============================================================

const std::vector<unsigned int>&
Mesh::GetIndices() const
{
    return indices;
}


// ============================================================
// Material index access
// ============================================================

unsigned int
Mesh::GetMaterialIndex() const
{
    return materialIndex;
}


// ============================================================
// Setup OpenGL mesh
// ============================================================

void Mesh::setupMesh()
{
    if (
        vertices.empty()
    )
    {
        std::cerr
            << "WARNING::MESH::NO_VERTICES"
            << std::endl;

        return;
    }


    glGenVertexArrays(
        1,
        &VAO
    );


    glGenBuffers(
        1,
        &VBO
    );


    glGenBuffers(
        1,
        &EBO
    );


    glBindVertexArray(
        VAO
    );


    glBindBuffer(
        GL_ARRAY_BUFFER,
        VBO
    );


    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertices.size()
            * sizeof(
                Vertex
            )
        ),
        vertices.data(),
        GL_STATIC_DRAW
    );


    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        EBO
    );


    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            indices.size()
            * sizeof(
                unsigned int
            )
        ),
        indices.empty()
            ? nullptr
            : indices.data(),
        GL_STATIC_DRAW
    );


    // ========================================================
    // Attribute 0: Position
    // ========================================================

    glEnableVertexAttribArray(
        0
    );


    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(
            Vertex
        ),
        reinterpret_cast<void*>(
            offsetof(
                Vertex,
                Position
            )
        )
    );


    // ========================================================
    // Attribute 1: Normal
    // ========================================================

    glEnableVertexAttribArray(
        1
    );


    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(
            Vertex
        ),
        reinterpret_cast<void*>(
            offsetof(
                Vertex,
                Normal
            )
        )
    );


    // ========================================================
    // Attribute 2: Texture coordinates
    // ========================================================

    glEnableVertexAttribArray(
        2
    );


    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(
            Vertex
        ),
        reinterpret_cast<void*>(
            offsetof(
                Vertex,
                TexCoords
            )
        )
    );


    // ========================================================
    // Attribute 3: Tangent
    // ========================================================

    glEnableVertexAttribArray(
        3
    );


    glVertexAttribPointer(
        3,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(
            Vertex
        ),
        reinterpret_cast<void*>(
            offsetof(
                Vertex,
                Tangent
            )
        )
    );


    // ========================================================
    // Attribute 4: Bitangent
    // ========================================================

    glEnableVertexAttribArray(
        4
    );


    glVertexAttribPointer(
        4,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(
            Vertex
        ),
        reinterpret_cast<void*>(
            offsetof(
                Vertex,
                Bitangent
            )
        )
    );


    glBindVertexArray(
        0
    );


    glBindBuffer(
        GL_ARRAY_BUFFER,
        0
    );
}


// ============================================================
// Draw mesh geometry
// ============================================================

void Mesh::Draw() const
{
    if (
        VAO == 0 ||
        indices.empty()
    )
    {
        return;
    }


    glBindVertexArray(
        VAO
    );


    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(
            indices.size()
        ),
        GL_UNSIGNED_INT,
        nullptr
    );


    glBindVertexArray(
        0
    );
}


// ============================================================
// Release OpenGL objects
// ============================================================

void Mesh::releaseOpenGLObjects()
{
    if (
        EBO != 0
    )
    {
        glDeleteBuffers(
            1,
            &EBO
        );

        EBO =
            0;
    }


    if (
        VBO != 0
    )
    {
        glDeleteBuffers(
            1,
            &VBO
        );

        VBO =
            0;
    }


    if (
        VAO != 0
    )
    {
        glDeleteVertexArrays(
            1,
            &VAO
        );

        VAO =
            0;
    }
}
