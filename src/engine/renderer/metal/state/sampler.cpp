#include "sampler.h"

Sampler::Sampler(MTL::Device &device)
{
    MTL::SamplerDescriptor* sd = MTL::SamplerDescriptor::alloc()->init();
    sd->setMinFilter(MTL::SamplerMinMagFilterNearest);      // when shrunk
    sd->setMagFilter(MTL::SamplerMinMagFilterNearest);      // when enlarged 
    sd->setMipFilter(MTL::SamplerMipFilterNotMipmapped);   // you have no mips yet
    sd->setSAddressMode(MTL::SamplerAddressModeRepeat);    // U wrapping
    sd->setTAddressMode(MTL::SamplerAddressModeRepeat);    // V wrapping

    state = device.newSamplerState(sd);

    sd->release();
}

Sampler::~Sampler()
{
    state->release();
}
