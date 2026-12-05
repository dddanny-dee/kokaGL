#ifndef INSTANCE_H
#define INSTANCE_H

#include "extern/Foundation/Foundation.hpp"
#include "extern/Metal/Metal.hpp"
#include "extern/QuartzCore/QuartzCore.hpp"

#include <print>

class MetalInstance {
public:
    MetalInstance();
    void PrintSpecs();
    ~MetalInstance();

    MTL::Device* device;
    MTL::CommandQueue* cmdq;
    MTL::CommandBuffer* cmdb;
private:
    NS::AutoreleasePool* pool;
};

#endif