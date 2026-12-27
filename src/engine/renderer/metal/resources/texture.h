#ifndef METAL_TEXTURE_H
#define METAL_TEXTURE_H

#include "engine/renderer/metal/context/instance.h"

#include <cstdint>

class Texture {
public:
    // Regular image allocator.
    Texture(MTL::Device& device, MTL::PixelFormat pixelFormat, uint32_t width, uint32_t height, const unsigned char *data);
    // Depth attatchment allocator
    Texture(MTL::Device& device, MTL::PixelFormat depthFormat, uint32_t fbWidth, uint32_t fbHeight);

    // Meant for depth textures
    void RealloateTexture(MTL::Device& device, uint32_t fbWidth, uint32_t fbHeight);

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = delete;
    Texture& operator=(Texture&&) = delete;
    ~Texture();

    MTL::Texture* texture;
    MTL::PixelFormat pixelFormat;
};
#endif