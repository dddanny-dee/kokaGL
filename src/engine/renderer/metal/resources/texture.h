#ifndef METAL_TEXTURE_H
#define METAL_TEXTURE_H

#include "engine/renderer/metal/context/instance.h"

#include <cstdint>

class Texture {
public:
    Texture(
        MTL::TextureUsage usage,
        MTL::StorageMode storageMode,
        MTL::PixelFormat pixelFormat,
        uint32_t width,
        uint32_t height,
        MTL::Device& device
    );
    
    void LoadImage(const unsigned char *data);
    void Resize(uint32_t width, uint32_t height);
    
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = delete;
    Texture& operator=(Texture&&) = delete;
    ~Texture();

    MTL::Texture* texture;
};
#endif