#ifndef RENDERFORMAT_H
#define RENDERFORMAT_H

#include "glm/glm.hpp"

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
};

#endif