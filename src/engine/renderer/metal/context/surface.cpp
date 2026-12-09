#include "surface.h"

Surface::Surface(MTL::Device &device, WindowMetal& window, NS::UInteger layerCount)
{
    layer = static_cast<CA::MetalLayer*>(window.Layer());
    layer->setDevice(&device);
    layer->setMaximumDrawableCount(layerCount);
    
    layer->setPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm);
}

Surface::~Surface()
{
    layer->release();
}
