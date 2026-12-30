#ifndef METAL_PIPELINE_H
#define METAL_PIPELINE_H

#include "engine/renderer/metal/context/instance.h"

class Pipeline {
public:

    // Depth and color.
    Pipeline(
        MTL::PixelFormat cpf,
        MTL::PixelFormat dpf,
        MTL::VertexDescriptor* vd,
        MTL::Function* vert,
        MTL::Function* frag,
        MTL::Device& device,
        NS::Error** error
    );
    
    // Depth only.
    Pipeline(
        MTL::PixelFormat dpf,
        MTL::VertexDescriptor* vd,
        MTL::Function* vert,
        MTL::Function* frag,
        MTL::Device& device,
        NS::Error** error
    );

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;
    Pipeline(Pipeline&&) = delete;
    Pipeline& operator=(Pipeline&&) = delete;
    ~Pipeline();

    MTL::RenderPipelineState* state;
};

#endif