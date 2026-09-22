#include "selectionManager.hpp"


namespace
{

    SelectionManager::SelectionType selectedType =
        SelectionManager::SelectionType::None;

    SceneObject* selectedObject =
        nullptr;

    Light* selectedLight =
        nullptr;

}


namespace SelectionManager
{

    void Select(
        SceneObject* object
    )
    {
        selectedObject =
            object;

        selectedLight =
            nullptr;

        selectedType =
            object != nullptr
                ? SelectionType::SceneObject
                : SelectionType::None;
    }


    void Select(
        Light* light
    )
    {
        selectedLight =
            light;

        selectedObject =
            nullptr;

        selectedType =
            light != nullptr
                ? SelectionType::Light
                : SelectionType::None;
    }


    void Clear()
    {
        selectedObject =
            nullptr;

        selectedLight =
            nullptr;

        selectedType =
            SelectionType::None;
    }


    SelectionType GetSelectionType()
    {
        return selectedType;
    }


    SceneObject* GetSelectedObject()
    {
        return selectedObject;
    }


    Light* GetSelectedLight()
    {
        return selectedLight;
    }


    bool HasSelection()
    {
        return
            selectedType !=
            SelectionType::None;
    }


    bool HasObjectSelection()
    {
        return
            selectedType ==
                SelectionType::SceneObject &&
            selectedObject != nullptr;
    }


    bool HasLightSelection()
    {
        return
            selectedType ==
                SelectionType::Light &&
            selectedLight != nullptr;
    }

}
