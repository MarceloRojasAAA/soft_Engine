#include "lightManager.hpp"

#include "light.hpp"
#include "pointLight.hpp"
#include "spotLight.hpp"

#include "../scene.hpp"

#include "../../../OpenGL/GL_shader.h"

#include <algorithm>
#include <memory>
#include <string>


void LightManager::Apply(
    Shader& shader,
    const Scene& scene
) const
{
    // ========================================================
    // Ambient lighting
    // ========================================================

    shader.setVec3(
        "ambientColor",
        ambientColor
    );


    // ========================================================
    // Directional light / sun
    // ========================================================

    shader.setVec3(
        "sun.direction",
        sun.direction
    );


    shader.setVec3(
        "sun.color",
        sun.color
    );


    shader.setFloat(
        "sun.intensity",
        sun.enabled
            ? sun.intensity
            : 0.0f
    );


    // ========================================================
    // Point lights owned by Scene
    // ========================================================

    int uploadedPointLightCount =
        0;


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


        const PointLight* pointLight =
            dynamic_cast<const PointLight*>(
                light.get()
            );


        if (
            pointLight == nullptr
        )
        {
            continue;
        }


        if (
            uploadedPointLightCount >=
            MaxPointLights
        )
        {
            break;
        }


        const std::string uniformPrefix =
            "pointLights[" +
            std::to_string(
                uploadedPointLightCount
            ) +
            "]";


        shader.setVec3(
            uniformPrefix +
                ".position",
            pointLight->transform.GetPosition()
        );


        shader.setVec3(
            uniformPrefix +
                ".color",
            pointLight->color
        );


        shader.setFloat(
            uniformPrefix +
                ".intensity",
            pointLight->intensity
        );


        shader.setFloat(
            uniformPrefix +
                ".range",
            pointLight->range
        );


        ++uploadedPointLightCount;
    }


    shader.setInt(
        "pointLightCount",
        uploadedPointLightCount
    );


    // ========================================================
    // Spot lights owned by Scene
    // ========================================================

    int uploadedSpotLightCount =
        0;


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


        const SpotLight* spotLight =
            dynamic_cast<const SpotLight*>(
                light.get()
            );


        if (
            spotLight == nullptr
        )
        {
            continue;
        }


        if (
            uploadedSpotLightCount >=
            MaxSpotLights
        )
        {
            break;
        }


        const std::string uniformPrefix =
            "spotLights[" +
            std::to_string(
                uploadedSpotLightCount
            ) +
            "]";


        // Keep the cone angles valid.
        // The outer cone must be wider than the inner cone.

        const float innerAngle =
            std::clamp(
                spotLight->innerAngle,
                0.0f,
                89.0f
            );


        const float outerAngle =
            std::clamp(
                std::max(
                    spotLight->outerAngle,
                    innerAngle + 0.1f
                ),
                0.1f,
                89.9f
            );


        shader.setVec3(
            uniformPrefix +
                ".position",
            spotLight->transform.GetPosition()
        );


        shader.setVec3(
            uniformPrefix +
                ".direction",
            spotLight->transform.GetForward()
        );


        shader.setVec3(
            uniformPrefix +
                ".color",
            spotLight->color
        );


        shader.setFloat(
            uniformPrefix +
                ".intensity",
            spotLight->intensity
        );


        shader.setFloat(
            uniformPrefix +
                ".range",
            spotLight->range
        );


        // The shader compares direction vectors using their
        // dot product, so upload the cosine of each angle.

        shader.setFloat(
            uniformPrefix +
                ".innerCutoff",
            glm::cos(
                glm::radians(
                    innerAngle
                )
            )
        );


        shader.setFloat(
            uniformPrefix +
                ".outerCutoff",
            glm::cos(
                glm::radians(
                    outerAngle
                )
            )
        );


        ++uploadedSpotLightCount;
    }


    shader.setInt(
        "spotLightCount",
        uploadedSpotLightCount
    );
}
