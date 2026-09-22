#ifndef SCENE_OBJECT_HPP
#define SCENE_OBJECT_HPP

#include "../Transform/transform.hpp"


class Model;
class Shader;


class SceneObject
{

public:

    explicit SceneObject(
        Model& model
    );


    void Draw(
        Shader& shader
    );


    [[nodiscard]]
    Model& GetModel();


    [[nodiscard]]
    const Model& GetModel() const;


    [[nodiscard]]
    Transform& GetTransform();


    [[nodiscard]]
    const Transform& GetTransform() const;


private:

    Model* model =
        nullptr;


    Transform transform;

};


#endif
