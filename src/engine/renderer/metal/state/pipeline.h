#ifndef METAL_PIPELINE_H
#define METAL_PIPELINE_H

#include "engine/renderer/metal/context/instance.h"

class Pipeline {
public:
    Pipeline(
        MTL::Device& device,
        MTL::PixelFormat pf,
        MTL::PixelFormat dspf,
        MTL::VertexDescriptor* vd,
        MTL::Function* vert,
        MTL::Function* frag,
        NS::Error** error
    );
    ~Pipeline();

    MTL::RenderPipelineState* state;
};

#endif