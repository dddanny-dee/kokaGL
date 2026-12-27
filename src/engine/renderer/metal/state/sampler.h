#ifndef METAL_SAMPLER_H
#define METAL_SAMPLER_H

#include "engine/renderer/metal/context/instance.h"

class Sampler {
public:
    // Creates a default sampler state
    Sampler(MTL::Device& device);

    Sampler(const Sampler&) = delete;
    Sampler& operator=(Sampler&) = delete;
    Sampler(Sampler&&) = delete;
    Sampler& operator=(Sampler&&) = delete;
    ~Sampler();

    MTL::SamplerState* state;
};

#endif