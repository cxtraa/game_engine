#pragma once

#include <glm/glm.hpp>
#include <array>
#include "consts.h"

struct Vertex {
    glm::vec3 position{};
    glm::vec2 texUVCoords{};
    std::array<int, C::Anim::maxBonesInfluence> boneIds{};
    std::array<float, C::Anim::maxBonesInfluence> weights{};
};