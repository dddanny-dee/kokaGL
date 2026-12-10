#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ProgressR::Texture {

    enum class PBRType {
        BaseColor,
        ORM,
        Normal
    };

    struct PBRImage {
        int32_t width;
        int32_t height;
        uint32_t hash;
        PBRType type;
        std::vector<unsigned char> bytes;
    };
}