#include "mousePicking.hpp"

#include "selectionManager.hpp"

#include "../../../AssetManager/Assets/model.hpp"

#include "../../Scene/Camera/camera.hpp"
#include "../../Scene/Lighting/light.hpp"
#include "../../Scene/SceneObject/sceneObject.hpp"
#include "../../Scene/scene.hpp"

#include <GLFW/glfw3.h>

#include <imgui.h>
#include <ImGuizmo.h>

#include <glm/gtc/matrix_inverse.hpp>

#include <cmath>
#include <limits>
#include <memory>
#include <vector>


namespace MousePicking
{

    namespace
    {

        bool previousLeftMouseDown =
            false;

    }


    void Update(
        GLFWwindow* window,
        const Camera& camera,
        Scene& scene
    )
    {
        if (
            window == nullptr
        )
        {
            return;
        }


        const bool leftMouseDown =
            glfwGetMouseButton(
                window,
                GLFW_MOUSE_BUTTON_LEFT
            ) ==
            GLFW_PRESS;


        const bool leftMouseClicked =
            leftMouseDown &&
            !previousLeftMouseDown;


        previousLeftMouseDown =
            leftMouseDown;


        if (
            !leftMouseClicked
        )
        {
            return;
        }


        if (
            ImGui::GetIO().WantCaptureMouse ||
            ImGuizmo::IsOver() ||
            ImGuizmo::IsUsing()
        )
        {
            return;
        }


        double mouseX =
            0.0;

        double mouseY =
            0.0;


        glfwGetCursorPos(
            window,
            &mouseX,
            &mouseY
        );


        int windowWidth =
            0;

        int windowHeight =
            0;


        glfwGetWindowSize(
            window,
            &windowWidth,
            &windowHeight
        );


        if (
            windowWidth <= 0 ||
            windowHeight <= 0
        )
        {
            return;
        }


        const Ray ray =
            CreateRay(
                mouseX,
                mouseY,
                static_cast<float>(
                    windowWidth
                ),
                static_cast<float>(
                    windowHeight
                ),
                camera
            );


        SceneObject* closestObject =
            nullptr;

        Light* closestLight =
            nullptr;


        float closestDistance =
            std::numeric_limits<float>::max();


        for (
            const std::unique_ptr<SceneObject>& object :
            scene.GetObjects()
        )
        {
            if (
                object == nullptr
            )
            {
                continue;
            }


            float objectHitDistance =
                0.0f;


            if (
                IntersectsObject(
                    ray,
                    *object,
                    objectHitDistance
                ) &&
                objectHitDistance <
                closestDistance
            )
            {
                closestDistance =
                    objectHitDistance;


                closestObject =
                    object.get();

                closestLight =
                    nullptr;
            }
        }


        for (
            const std::unique_ptr<Light>& light :
            scene.GetLights()
        )
        {
            if (
                light == nullptr ||
                !light->enabled
            )
            {
                continue;
            }


            float lightHitDistance =
                0.0f;


            if (
                IntersectsSphere(
                    ray,
                    light->transform.GetPosition(),
                    light->selectionRadius,
                    lightHitDistance
                ) &&
                lightHitDistance <
                closestDistance
            )
            {
                closestDistance =
                    lightHitDistance;


                closestLight =
                    light.get();

                closestObject =
                    nullptr;
            }
        }


        if (
            closestLight != nullptr
        )
        {
            SelectionManager::Select(
                closestLight
            );
        }
        else if (
            closestObject != nullptr
        )
        {
            SelectionManager::Select(
                closestObject
            );
        }
        else
        {
            SelectionManager::Clear();
        }
    }


    Ray CreateRay(
        double mouseX,
        double mouseY,
        float viewportWidth,
        float viewportHeight,
        const Camera& camera
    )
    {
        const float normalizedX =
            static_cast<float>(
                (2.0 * mouseX) /
                viewportWidth -
                1.0
            );


        const float normalizedY =
            static_cast<float>(
                1.0 -
                (2.0 * mouseY) /
                viewportHeight
            );


        const glm::vec4 clipCoordinates(
            normalizedX,
            normalizedY,
            -1.0f,
            1.0f
        );


        glm::vec4 eyeCoordinates =
            glm::inverse(
                camera.GetProjectionMatrix()
            ) *
            clipCoordinates;


        eyeCoordinates =
            glm::vec4(
                eyeCoordinates.x,
                eyeCoordinates.y,
                -1.0f,
                0.0f
            );


        const glm::vec3 worldDirection =
            glm::normalize(
                glm::vec3(
                    glm::inverse(
                        camera.GetViewMatrix()
                    ) *
                    eyeCoordinates
                )
            );


        return Ray{
            camera.Position,
            worldDirection
        };
    }


    bool IntersectsSphere(
        const Ray& ray,
        const glm::vec3& center,
        float radius,
        float& hitDistance
    )
    {
        if (
            radius <= 0.0f
        )
        {
            return false;
        }


        const glm::vec3 originToCenter =
            ray.origin -
            center;


        const float directionLengthSquared =
            glm::dot(
                ray.direction,
                ray.direction
            );


        if (
            directionLengthSquared <=
            std::numeric_limits<float>::epsilon()
        )
        {
            return false;
        }


        const float halfB =
            glm::dot(
                originToCenter,
                ray.direction
            );


        const float c =
            glm::dot(
                originToCenter,
                originToCenter
            ) -
            radius *
            radius;


        const float discriminant =
            halfB *
            halfB -
            directionLengthSquared *
            c;


        if (
            discriminant < 0.0f
        )
        {
            return false;
        }


        const float squareRoot =
            std::sqrt(
                discriminant
            );


        const float nearDistance =
            (
                -halfB -
                squareRoot
            ) /
            directionLengthSquared;


        const float farDistance =
            (
                -halfB +
                squareRoot
            ) /
            directionLengthSquared;


        if (
            nearDistance >= 0.0f
        )
        {
            hitDistance =
                nearDistance;


            return true;
        }


        if (
            farDistance >= 0.0f
        )
        {
            hitDistance =
                farDistance;


            return true;
        }


        return false;
    }


    bool IntersectsTriangle(
        const Ray& ray,
        const glm::vec3& vertexA,
        const glm::vec3& vertexB,
        const glm::vec3& vertexC,
        float& hitDistance
    )
    {
        constexpr float epsilon =
            0.000001f;


        const glm::vec3 edge1 =
            vertexB -
            vertexA;


        const glm::vec3 edge2 =
            vertexC -
            vertexA;


        const glm::vec3 directionCrossEdge2 =
            glm::cross(
                ray.direction,
                edge2
            );


        const float determinant =
            glm::dot(
                edge1,
                directionCrossEdge2
            );


        if (
            std::abs(
                determinant
            ) <
            epsilon
        )
        {
            return false;
        }


        const float inverseDeterminant =
            1.0f /
            determinant;


        const glm::vec3 originOffset =
            ray.origin -
            vertexA;


        const float triangleU =
            glm::dot(
                originOffset,
                directionCrossEdge2
            ) *
            inverseDeterminant;


        if (
            triangleU < 0.0f ||
            triangleU > 1.0f
        )
        {
            return false;
        }


        const glm::vec3 originCrossEdge1 =
            glm::cross(
                originOffset,
                edge1
            );


        const float triangleV =
            glm::dot(
                ray.direction,
                originCrossEdge1
            ) *
            inverseDeterminant;


        if (
            triangleV < 0.0f ||
            triangleU +
            triangleV >
            1.0f
        )
        {
            return false;
        }


        const float distance =
            glm::dot(
                edge2,
                originCrossEdge1
            ) *
            inverseDeterminant;


        if (
            distance <= epsilon
        )
        {
            return false;
        }


        hitDistance =
            distance;


        return true;
    }


    bool IntersectsObject(
        const Ray& worldRay,
        const SceneObject& object,
        float& hitDistance
    )
    {
        const glm::mat4 objectMatrix =
            object.GetTransform().GetMatrix();


        const glm::mat4 inverseObjectMatrix =
            glm::inverse(
                objectMatrix
            );


        const glm::vec3 localRayOrigin =
            glm::vec3(
                inverseObjectMatrix *
                glm::vec4(
                    worldRay.origin,
                    1.0f
                )
            );


        const glm::vec3 localRayDirection =
            glm::normalize(
                glm::vec3(
                    inverseObjectMatrix *
                    glm::vec4(
                        worldRay.direction,
                        0.0f
                    )
                )
            );


        const Ray localRay{
            localRayOrigin,
            localRayDirection
        };


        bool objectWasHit =
            false;


        float closestLocalDistance =
            std::numeric_limits<float>::max();


        const Model& model =
            object.GetModel();


        for (
            const Mesh& mesh :
            model.GetMeshes()
        )
        {
            const std::vector<Vertex>& vertices =
                mesh.GetVertices();


            const std::vector<unsigned int>& indices =
                mesh.GetIndices();


            for (
                std::size_t index = 0;
                index + 2 < indices.size();
                index += 3
            )
            {
                const unsigned int indexA =
                    indices[index];


                const unsigned int indexB =
                    indices[index + 1];


                const unsigned int indexC =
                    indices[index + 2];


                if (
                    indexA >= vertices.size() ||
                    indexB >= vertices.size() ||
                    indexC >= vertices.size()
                )
                {
                    continue;
                }


                float triangleHitDistance =
                    0.0f;


                if (
                    IntersectsTriangle(
                        localRay,
                        vertices[indexA].Position,
                        vertices[indexB].Position,
                        vertices[indexC].Position,
                        triangleHitDistance
                    ) &&
                    triangleHitDistance <
                    closestLocalDistance
                )
                {
                    closestLocalDistance =
                        triangleHitDistance;


                    objectWasHit =
                        true;
                }
            }
        }


        if (
            !objectWasHit
        )
        {
            return false;
        }


        const glm::vec3 localHitPosition =
            localRay.origin +
            localRay.direction *
            closestLocalDistance;


        const glm::vec3 worldHitPosition =
            glm::vec3(
                objectMatrix *
                glm::vec4(
                    localHitPosition,
                    1.0f
                )
            );


        hitDistance =
            glm::length(
                worldHitPosition -
                worldRay.origin
            );


        return true;
    }

}
