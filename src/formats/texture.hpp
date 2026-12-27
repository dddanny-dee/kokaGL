#pragma once

#include <vector>
#include <cstdint>

namespace ProgressR::Texture {

    enum class PBRType {
        BaseColor,
        ORM,
        Normal,
        Unknown
    };

    struct Image {
        int32_t width;
        int32_t height;
        uint32_t hash;
        PBRType type;
        std::vector<unsigned char> bytes;
    };
}