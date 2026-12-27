#pragma once

#include "formats/vertex.hpp"
#include "formats/texture.hpp"

#include "glm/gtc/quaternion.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace ProgressR {
    struct Geometry {
        std::vector<Vertex::PNU> vertices;
        std::vector<uint32_t> indices;
    };

    struct Material {
        // 0: base color, 1: ORM, 2: normal
        std::array<Texture::Image, 3> textures;
        float roughness = 1.f;
        float metallic = 1.f;
    };

    struct LocalTransform {
        glm::vec3 position = {0.f, 0.f, 0.f};
        glm::quat orientation = {1.f, 0.f, 0.f, 0.f};
        glm::vec3 scale = {1.f, 1.f, 1.f};
    };

    struct Drawable {
        Geometry geometry;
        Material material;
        LocalTransform transform;
    };
}