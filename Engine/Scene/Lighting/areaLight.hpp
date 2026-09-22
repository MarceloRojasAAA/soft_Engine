#pragma once

#include "light.hpp"

struct AreaLight : public Light
{
    glm::vec3 position{0.0f};
    glm::vec3 direction{0.0f, -1.0f, 0.0f};

    glm::vec2 size{2.0f, 2.0f};
};
