#ifndef METAL_SURFACE_H
#define METAL_SURFACE_H

#include "window/window.h"
#include "engine/renderer/metal/context/instance.h"

class Surface {
public:
    Surface(MTL::Device& device, WindowMetal& window, NS::UInteger layerCount);

    Surface(const Surface&) = delete;
    Surface operator=(const Surface&) = delete;
    Surface(Surface&&) = delete;
    Surface& operator=(Surface&&) = delete;
    ~Surface();

    CA::MetalLayer* layer;
};

#endif