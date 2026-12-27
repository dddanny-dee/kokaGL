#ifndef METAL_INSTANCE_H
#define METAL_INSTANCE_H

#include "third_party/Foundation/Foundation.hpp"
#include "third_party/Metal/Metal.hpp"
#include "third_party/QuartzCore/QuartzCore.hpp"

class MetalInstance {
public:
    MetalInstance();

    MetalInstance(const MetalInstance&) = delete;
    MetalInstance& operator=(const MetalInstance&) = delete;
    MetalInstance(MetalInstance&&) = delete;
    MetalInstance& operator=(MetalInstance&&) = delete;
    ~MetalInstance();

    MTL::Device* device;
    MTL::CommandQueue* cmdq;
private:
    NS::AutoreleasePool* pool;
};

#endif