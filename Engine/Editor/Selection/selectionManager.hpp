#ifndef SELECTION_MANAGER_HPP
#define SELECTION_MANAGER_HPP


class SceneObject;
struct Light;


namespace SelectionManager
{

    enum class SelectionType
    {
        None,
        SceneObject,
        Light
    };


    void Select(
        SceneObject* object
    );


    void Select(
        Light* light
    );


    void Clear();


    [[nodiscard]]
    SelectionType GetSelectionType();


    [[nodiscard]]
    SceneObject* GetSelectedObject();


    [[nodiscard]]
    Light* GetSelectedLight();


    [[nodiscard]]
    bool HasSelection();


    [[nodiscard]]
    bool HasObjectSelection();


    [[nodiscard]]
    bool HasLightSelection();

}


#endif
