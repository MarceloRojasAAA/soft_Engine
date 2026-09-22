#include "sceneObject.hpp"

#include "../../../AssetManager/Assets/model.hpp"
#include "../../../OpenGL/GL_shader.h"


SceneObject::SceneObject(
    Model& model
)
    : model(
        &model
    )
{
}


void SceneObject::Draw(
    Shader& shader
)
{
    if (
        model == nullptr
    )
    {
        return;
    }


    shader.setMat4(
        "model",
        transform.GetMatrix()
    );


    model->Draw(
        shader
    );
}


Model& SceneObject::GetModel()
{
    return *model;
}


const Model& SceneObject::GetModel() const
{
    return *model;
}


Transform& SceneObject::GetTransform()
{
    return transform;
}


const Transform& SceneObject::GetTransform() const
{
    return transform;
}
