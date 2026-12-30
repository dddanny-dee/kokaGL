#include "texture.h"

Texture::Texture(
    MTL::TextureUsage usage,
    MTL::StorageMode storageMode,
    MTL::PixelFormat pixelFormat,
    uint32_t width,
    uint32_t height,
    MTL::Device& device
)
{
    MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();

    txd->setUsage(usage);
    txd->setStorageMode(storageMode);
    txd->setPixelFormat(pixelFormat);
    txd->setWidth(width);
    txd->setHeight(height);

    texture = device.newTexture(txd);

    txd->release();
}

void Texture::LoadImage(const unsigned char *data)
{   
    auto width = texture->width();
    auto height = texture->height();

    texture->replaceRegion(
        MTL::Region(
            0,
            0,
            width,
            height
        ),
        0,
        data,
        width * 4
    );
}

void Texture::Resize(uint32_t width, uint32_t height)
{
    auto device = texture->device();
    auto usage = texture->usage();
    auto storageMode = texture->storageMode();
    auto pixelFormat = texture->pixelFormat();

    texture->release();

   MTL::TextureDescriptor* txd = MTL::TextureDescriptor::alloc()->init();

    txd->setUsage(usage);
    txd->setStorageMode(storageMode);
    txd->setPixelFormat(pixelFormat);
    txd->setWidth(width);
    txd->setHeight(height);

    texture = device->newTexture(txd);

    txd->release();
}

Texture::~Texture()
{
    texture->release();
}
