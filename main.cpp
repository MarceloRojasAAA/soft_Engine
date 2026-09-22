#include "BackEnd/backEnd.h"

#include "AssetManager/assetManager.h"
#include "Renderer/textureManager.hpp"

#include "Engine/engine.hpp"


int main()
{
    if (!BackEnd::Init()) {
        return -1;
    }

    Engine engine;

    if (!engine.Init()) {
        return -1;
    }

    while (BackEnd::windowIsOpen()) {

        BackEnd::beginFrame();


        engine.Update();


        engine.Draw();


        BackEnd::endFrame();
    }

    engine.Shutdown();
    AssetManager::ClearModels();
    TextureManager::Get().Clear();
    return 0;
}
