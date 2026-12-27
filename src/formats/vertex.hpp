#pragma once

#include "glm/vec2.hpp"
#include "glm/vec3.hpp"

namespace ProgressR::Vertex {
    struct PNU {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };  

    struct PNCU {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
        glm::vec2 uv;
    };
}