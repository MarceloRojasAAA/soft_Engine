#include "transform.hpp"

#include <glm/gtc/matrix_transform.hpp>


void Transform::SetPosition(
    const glm::vec3& newPosition
)
{
    position =
        newPosition;
}


void Transform::SetRotation(
    const glm::vec3& newRotationDegrees
)
{
    rotationDegrees =
        newRotationDegrees;
}


void Transform::SetScale(
    const glm::vec3& newScale
)
{
    scale =
        newScale;
}


void Transform::SetScale(
    float uniformScale
)
{
    scale =
        glm::vec3(
            uniformScale
        );
}


const glm::vec3&
Transform::GetPosition() const
{
    return position;
}


const glm::vec3&
Transform::GetRotation() const
{
    return rotationDegrees;
}


const glm::vec3&
Transform::GetScale() const
{
    return scale;
}


glm::mat4 Transform::GetMatrix() const
{
    glm::mat4 matrix{
        1.0f
    };


    matrix =
        glm::translate(
            matrix,
            position
        );


    matrix =
        glm::rotate(
            matrix,
            glm::radians(
                rotationDegrees.x
            ),
            glm::vec3(
                1.0f,
                0.0f,
                0.0f
            )
        );


    matrix =
        glm::rotate(
            matrix,
            glm::radians(
                rotationDegrees.y
            ),
            glm::vec3(
                0.0f,
                1.0f,
                0.0f
            )
        );


    matrix =
        glm::rotate(
            matrix,
            glm::radians(
                rotationDegrees.z
            ),
            glm::vec3(
                0.0f,
                0.0f,
                1.0f
            )
        );


    matrix =
        glm::scale(
            matrix,
            scale
        );


    return matrix;
}


glm::vec3 Transform::GetForward() const
{
    // Build a rotation-only matrix so position and scale
    // cannot affect the direction.

    glm::mat4 rotationMatrix{
        1.0f
    };


    rotationMatrix =
        glm::rotate(
            rotationMatrix,
            glm::radians(
                rotationDegrees.x
            ),
            glm::vec3(
                1.0f,
                0.0f,
                0.0f
            )
        );


    rotationMatrix =
        glm::rotate(
            rotationMatrix,
            glm::radians(
                rotationDegrees.y
            ),
            glm::vec3(
                0.0f,
                1.0f,
                0.0f
            )
        );


    rotationMatrix =
        glm::rotate(
            rotationMatrix,
            glm::radians(
                rotationDegrees.z
            ),
            glm::vec3(
                0.0f,
                0.0f,
                1.0f
            )
        );


    // OpenGL's conventional forward direction is local -Z.
    return glm::normalize(
        glm::vec3(
            rotationMatrix *
            glm::vec4(
                0.0f,
                0.0f,
                -1.0f,
                0.0f
            )
        )
    );
}
