#include "texture.h"

Texture::Texture(MTL::Device &device, const unsigned char *data, uint32_t width, uint32_t height)
{
    MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();
    txd->setPixelFormat(MTL::PixelFormat::PixelFormatRGBA8Unorm);
    txd->setWidth(width);
    txd->setHeight(height);
    txd->setUsage(MTL::TextureUsageShaderRead);

    texture = device.newTexture(txd);
    texture->replaceRegion(
        MTL::Region(0,0, width, height),
        0,
        data,
        width * 4
    );

    txd->release();
}

Texture::~Texture()
{
    texture->release();
}
