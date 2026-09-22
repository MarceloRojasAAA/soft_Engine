#pragma once

#include "light.hpp"


struct PointLight : public Light
{
    PointLight()
    {
        type = LightType::Point;
        name = "Point Light";
    }

    float range{ 10.0f };
};