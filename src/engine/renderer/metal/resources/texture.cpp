#include "texture.h"

Texture::Texture(MTL::Device &device, MTL::PixelFormat colorFormat, uint32_t width, uint32_t height, const unsigned char *data)
{
    this->pixelFormat = colorFormat;

    MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();

    txd->setPixelFormat(colorFormat);
    txd->setWidth(width);
    txd->setHeight(height);

    txd->setUsage(MTL::TextureUsageShaderRead);
    txd->setStorageMode(MTL::StorageModeShared);

    texture = device.newTexture(txd);
    texture->replaceRegion(
        MTL::Region(0,0, width, height),
        0,
        data,
        width * 4
    );

    txd->release();
}

Texture::Texture(MTL::Device &device, MTL::PixelFormat depthFormat, uint32_t fbWidth, uint32_t fbHeight)
{
    this->pixelFormat = depthFormat;

    MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();

    txd->setPixelFormat(depthFormat);
    txd->setWidth(fbWidth);
    txd->setHeight(fbHeight);

    txd->setUsage(MTL::TextureUsageRenderTarget);
    txd->setStorageMode(MTL::StorageModePrivate);

    texture = device.newTexture(txd);

    txd->release();
}

void Texture::RealloateTexture(MTL::Device &device, uint32_t fbWidth, uint32_t fbHeight)
{
    texture->release();

    MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();

    txd->setPixelFormat(pixelFormat);
    txd->setWidth(fbWidth);
    txd->setHeight(fbHeight);

    txd->setUsage(MTL::TextureUsageRenderTarget);
    txd->setStorageMode(MTL::StorageModePrivate);

    texture = device.newTexture(txd);

    txd->release();
}

Texture::~Texture()
{
    texture->release();
}
