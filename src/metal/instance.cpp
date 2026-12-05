#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION

#include "instance.h"

MetalInstance::MetalInstance() {
    pool = NS::AutoreleasePool::alloc()->init();
    device = MTL::CreateSystemDefaultDevice();
    cmdq = device->newCommandQueue();
}

void MetalInstance::PrintSpecs()
{

}

MetalInstance::~MetalInstance()
{
    pool->release();
}