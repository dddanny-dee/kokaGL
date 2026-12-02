#ifndef RENDERFORMAT_H
#define RENDERFORMAT_H

#include "glm/glm.hpp"

namespace VertexFormat {
    // Vertex struct that contains Position, Normal, UV 
    struct PNUVertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };  

    // Vertex struct that contains Position, Normal, Color, UV 
    struct PNCUVertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
        glm::vec2 uv;
    };
};

#endif