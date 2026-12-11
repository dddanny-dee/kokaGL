#ifndef METAL_INSTANCE_H
#define METAL_INSTANCE_H

#include "third_party/Foundation/Foundation.hpp"
#include "third_party/Metal/Metal.hpp"
#include "third_party/QuartzCore/QuartzCore.hpp"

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