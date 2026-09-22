#pragma once

#include <glm/glm.hpp>


struct GLFWwindow;

class Camera;
class Scene;
class SceneObject;


namespace MousePicking
{

    struct Ray
    {
        glm::vec3 origin{
            0.0f,
            0.0f,
            0.0f
        };

        glm::vec3 direction{
            0.0f,
            0.0f,
            -1.0f
        };
    };


    void Update(
        GLFWwindow* window,
        const Camera& camera,
        Scene& scene
    );


    [[nodiscard]]
    Ray CreateRay(
        double mouseX,
        double mouseY,
        float viewportWidth,
        float viewportHeight,
        const Camera& camera
    );


    [[nodiscard]]
    bool IntersectsSphere(
        const Ray& ray,
        const glm::vec3& center,
        float radius,
        float& hitDistance
    );


    [[nodiscard]]
    bool IntersectsTriangle(
        const Ray& ray,
        const glm::vec3& vertexA,
        const glm::vec3& vertexB,
        const glm::vec3& vertexC,
        float& hitDistance
    );


    [[nodiscard]]
    bool IntersectsObject(
        const Ray& worldRay,
        const SceneObject& object,
        float& hitDistance
    );

}