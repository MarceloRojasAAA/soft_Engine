#include "gizmo.hpp"

#include "../Selection/selectionManager.hpp"

#include "../../Scene/Camera/camera.hpp"
#include "../../Scene/Lighting/light.hpp"
#include "../../Scene/SceneObject/sceneObject.hpp"

#include <imgui.h>
#include <ImGuizmo.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


namespace Gizmo
{

    namespace
    {

        ImGuizmo::OPERATION currentOperation =
            ImGuizmo::TRANSLATE;


        ImGuizmo::MODE currentMode =
            ImGuizmo::LOCAL;


        Transform* activeTransform =
            nullptr;


        glm::mat4 workingMatrix{
            1.0f
        };


        bool wasUsing =
            false;

    }


    void Draw(
        const Camera& camera,
        float viewportX,
        float viewportY,
        float viewportWidth,
        float viewportHeight
    )
    {
        // ========================================================
        // Find the transform belonging to the selected item
        // ========================================================

        Transform* selectedTransform =
            nullptr;


        if (
            SelectionManager::HasObjectSelection()
        )
        {
            SceneObject* selectedObject =
                SelectionManager::GetSelectedObject();


            if (
                selectedObject != nullptr
            )
            {
                selectedTransform =
                    &selectedObject->GetTransform();
            }
        }
        else if (
            SelectionManager::HasLightSelection()
        )
        {
            Light* selectedLight =
                SelectionManager::GetSelectedLight();


            if (
                selectedLight != nullptr
            )
            {
                selectedTransform =
                    &selectedLight->transform;
            }
        }


        if (
            selectedTransform == nullptr
        )
        {
            activeTransform =
                nullptr;

            workingMatrix =
                glm::mat4(
                    1.0f
                );

            wasUsing =
                false;

            return;
        }


        if (
            viewportWidth <= 0.0f ||
            viewportHeight <= 0.0f
        )
        {
            return;
        }


        // ========================================================
        // Keyboard controls
        // ========================================================

        if (
            !ImGui::GetIO().WantTextInput
        )
        {
            if (
                ImGui::IsKeyPressed(
                    ImGuiKey_W
                )
            )
            {
                currentOperation =
                    ImGuizmo::TRANSLATE;
            }


            if (
                ImGui::IsKeyPressed(
                    ImGuiKey_E
                )
            )
            {
                currentOperation =
                    ImGuizmo::ROTATE;
            }


            if (
                ImGui::IsKeyPressed(
                    ImGuiKey_R
                )
            )
            {
                currentOperation =
                    ImGuizmo::SCALE;
            }


            if (
                ImGui::IsKeyPressed(
                    ImGuiKey_Space
                )
            )
            {
                if (
                    currentOperation ==
                    ImGuizmo::TRANSLATE
                )
                {
                    currentOperation =
                        ImGuizmo::ROTATE;
                }
                else if (
                    currentOperation ==
                    ImGuizmo::ROTATE
                )
                {
                    currentOperation =
                        ImGuizmo::SCALE;
                }
                else
                {
                    currentOperation =
                        ImGuizmo::TRANSLATE;
                }
            }


            if (
                ImGui::IsKeyPressed(
                    ImGuiKey_Q
                )
            )
            {
                currentMode =
                    currentMode ==
                    ImGuizmo::LOCAL
                        ? ImGuizmo::WORLD
                        : ImGuizmo::LOCAL;
            }
        }


        // ========================================================
        // Synchronize the gizmo matrix
        // ========================================================

        if (
            activeTransform != selectedTransform ||
            !wasUsing
        )
        {
            activeTransform =
                selectedTransform;

            workingMatrix =
                selectedTransform->GetMatrix();
        }


        const glm::mat4 viewMatrix =
            camera.GetViewMatrix();


        const glm::mat4 projectionMatrix =
            camera.GetProjectionMatrix();


        // ========================================================
        // Draw the gizmo
        // ========================================================

        ImGuizmo::SetOrthographic(
            false
        );


        ImGuizmo::SetDrawlist(
            ImGui::GetForegroundDrawList()
        );


        ImGuizmo::SetRect(
            viewportX,
            viewportY,
            viewportWidth,
            viewportHeight
        );


        ImGuizmo::Manipulate(
            glm::value_ptr(
                viewMatrix
            ),
            glm::value_ptr(
                projectionMatrix
            ),
            currentOperation,
            currentMode,
            glm::value_ptr(
                workingMatrix
            )
        );


        const bool usingGizmo =
            ImGuizmo::IsUsing();


        // ========================================================
        // Apply the manipulated matrix to the transform
        // ========================================================

        if (
            usingGizmo
        )
        {
            float translation[3]{
                0.0f,
                0.0f,
                0.0f
            };


            float rotation[3]{
                0.0f,
                0.0f,
                0.0f
            };


            float scale[3]{
                1.0f,
                1.0f,
                1.0f
            };


            ImGuizmo::DecomposeMatrixToComponents(
                glm::value_ptr(
                    workingMatrix
                ),
                translation,
                rotation,
                scale
            );


            selectedTransform->SetPosition(
                glm::vec3(
                    translation[0],
                    translation[1],
                    translation[2]
                )
            );


            selectedTransform->SetRotation(
                glm::vec3(
                    rotation[0],
                    rotation[1],
                    rotation[2]
                )
            );


            selectedTransform->SetScale(
                glm::vec3(
                    scale[0],
                    scale[1],
                    scale[2]
                )
            );
        }


        wasUsing =
            usingGizmo;
    }

}
