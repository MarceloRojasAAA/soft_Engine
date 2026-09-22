#include "scene.hpp"

#include "Lighting/pointLight.hpp"
#include "Lighting/spotLight.hpp"


SceneObject& Scene::CreateObject(
    Model& model
)
{
    objects.push_back(
        std::make_unique<SceneObject>(
            model
        )
    );


    return *objects.back();
}


PointLight& Scene::CreatePointLight()
{
    std::unique_ptr<PointLight> pointLight =
        std::make_unique<PointLight>();


    pointLight->id =
        nextLightID++;


    PointLight& createdLight =
        *pointLight;


    lights.push_back(
        std::move(
            pointLight
        )
    );


    return createdLight;
}


SpotLight& Scene::CreateSpotLight()
{
    std::unique_ptr<SpotLight> spotLight =
        std::make_unique<SpotLight>();


    spotLight->id =
        nextLightID++;


    SpotLight& createdLight =
        *spotLight;


    lights.push_back(
        std::move(
            spotLight
        )
    );


    return createdLight;
}


void Scene::Draw(
    Shader& shader
)
{
    for (
        const std::unique_ptr<SceneObject>& object :
        objects
    )
    {
        if (
            object == nullptr
        )
        {
            continue;
        }


        object->Draw(
            shader
        );
    }
}


const std::vector<std::unique_ptr<SceneObject>>&
Scene::GetObjects() const
{
    return objects;
}


std::vector<std::unique_ptr<Light>>&
Scene::GetLights()
{
    return lights;
}


const std::vector<std::unique_ptr<Light>>&
Scene::GetLights() const
{
    return lights;
}
