#ifndef PIPELINE_H
#define PIPELINE_H

#include "metal/instance.h"

class Pipeline {
public:
    Pipeline(MTL::Device& device, );

    MTL::RenderPipelineState Get();

    ~Pipeline();
private:
    MTL::RenderPipelineState* rps;
};

#endif