#pragma once

#include "formats/vertex.hpp"
#include "formats/texture.hpp"

#include "glm/gtc/quaternion.hpp"

#include <cstdint>
#include <vector>

namespace ProgressR::Primitive {
    struct PBR {
        std::vector<ProgressR::Vertex::PNU> vertices;
        std::vector<uint32_t> indices;
        std::vector<ProgressR::Texture::PBRImage> textures;
        glm::vec3 position = {0.f, 0.f, 0.f};
        glm::quat orientation = {1.f, 0.f, 0.f, 0.f};
        glm::vec3 scale = {1.f, 1.f, 1.f};
        float pbrRoughness;
        float pbrMetallic;
    };
}