#ifndef PIPELINE_H
#define PIPELINE_H

#include "metal/instance.h"

class Pipeline {
public:
    Pipeline(MTL::Device& device, MTL::Function* vs, MTL::Function* fs, MTL::PixelFormat pf, MTL::VertexDescriptor* vbld);

    MTL::RenderPipelineState* Get();

    ~Pipeline();
private:
    MTL::RenderPipelineState* rps;
    MTL::RenderPipelineDescriptor* rpds;
};

#endif