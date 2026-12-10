#ifndef METAL_DEPTHSTENCIL_H
#define METAL_DEPTHSTENCIL_H

#include "engine/renderer/metal/context/instance.h"

class DepthStencil {
public:
    DepthStencil(MTL::Device& device);
    ~DepthStencil();

    MTL::DepthStencilState* state;
};

#endif