#ifndef TRANSFORM_HPP
#define TRANSFORM_HPP

#include <glm/glm.hpp>


class Transform
{
public:

    void SetPosition(
        const glm::vec3& position
    );


    void SetRotation(
        const glm::vec3& rotationDegrees
    );


    void SetScale(
        const glm::vec3& scale
    );


    void SetScale(
        float uniformScale
    );


    [[nodiscard]]
    const glm::vec3& GetPosition() const;


    [[nodiscard]]
    const glm::vec3& GetRotation() const;


    [[nodiscard]]
    const glm::vec3& GetScale() const;


    [[nodiscard]]
    glm::mat4 GetMatrix() const;


    [[nodiscard]]
    glm::vec3 GetForward() const;


private:

    glm::vec3 position{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 rotationDegrees{
        0.0f,
        0.0f,
        0.0f
    };


    glm::vec3 scale{
        1.0f,
        1.0f,
        1.0f
    };

};


#endif