#ifndef SCENE_HPP
#define SCENE_HPP

#include "SceneObject/sceneObject.hpp"

#include "Lighting/light.hpp"

#include <memory>
#include <vector>


class Model;
class Shader;

struct PointLight;
struct SpotLight;


class Scene
{
public:

    SceneObject& CreateObject(
        Model& model
    );


    PointLight& CreatePointLight();

    SpotLight& CreateSpotLight();


    void Draw(
        Shader& shader
    );


    [[nodiscard]]
    const std::vector<std::unique_ptr<SceneObject>>&
    GetObjects() const;


    [[nodiscard]]
    std::vector<std::unique_ptr<Light>>&
    GetLights();


    [[nodiscard]]
    const std::vector<std::unique_ptr<Light>>&
    GetLights() const;


private:

    std::vector<std::unique_ptr<SceneObject>>
        objects;


    std::vector<std::unique_ptr<Light>>
        lights;


    LightID nextLightID{
        1
    };

};


#endif