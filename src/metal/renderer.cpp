#include "renderer.h"

Renderer::Renderer(Window &window, NS::UInteger layercount)
{
    layer = static_cast<CA::MetalLayer*>(window.GetMetalLayer());
    layer->setDevice(instance.device);

    layer->setMaximumDrawableCount(2);
    layer->setPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm);
    layer->setWantsExtendedDynamicRangeContent(false);
}

