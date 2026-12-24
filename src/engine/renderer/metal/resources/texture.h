#ifndef METAL_TEXTURE_H
#define METAL_TEXTURE_H

#include "engine/renderer/metal/context/instance.h"

#include <cstdint>

class Texture {
public:
    Texture(MTL::Device& device, const unsigned char* data, uint32_t width, uint32_t height);
    ~Texture();

    MTL::Texture* texture;
};

#endif