#pragma once


class Camera;


namespace Gizmo
{

    void Draw(
        const Camera& camera,
        float viewportX,
        float viewportY,
        float viewportWidth,
        float viewportHeight
    );

}