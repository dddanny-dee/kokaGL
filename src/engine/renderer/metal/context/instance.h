#ifndef METAL_INSTANCE_H
#define METAL_INSTANCE_H

#include "extern/Foundation/Foundation.hpp"
#include "extern/Metal/Metal.hpp"
#include "extern/QuartzCore/QuartzCore.hpp"

class MetalInstance {
public:
    MetalInstance();
    ~MetalInstance();

    MTL::Device* device;
    MTL::CommandQueue* cmdq;
private:
    NS::AutoreleasePool* pool;
};

#endif