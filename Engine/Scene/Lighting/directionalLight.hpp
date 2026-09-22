#pragma once

#include "light.hpp"

struct DirectionalLight : public Light
{   
    glm::vec3 direction{-0.3f, -1.0f, -0.2f};
};
