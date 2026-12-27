#ifndef METAL_TEXTURE_H
#define METAL_TEXTURE_H

#include "engine/renderer/metal/context/instance.h"

#include <cstdint>

class Texture {
public:
    Texture(MTL::Device& device, const unsigned char* data, uint32_t width, uint32_t height);

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = delete;
    Texture& operator=(Texture&&) = delete;
    ~Texture();

    MTL::Texture* texture;
};

#endif