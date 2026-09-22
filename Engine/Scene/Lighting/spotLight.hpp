#pragma once

#include "light.hpp"


struct SpotLight : public Light
{
    SpotLight()
    {
        type = LightType::Spot;
        name = "Spot Light";
    }


    float range{
        10.0f
    };


    // Angles are measured outward from the center direction,
    // not the full diameter of the cone.
    float innerAngle{
        15.0f
    };


    float outerAngle{
        25.0f
    };
};