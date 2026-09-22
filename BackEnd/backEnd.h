#pragma once

namespace BackEnd
{
    bool Init();

    void beginFrame();
    void endFrame();

    bool windowIsOpen();
    void forceCloseWindow();
}
