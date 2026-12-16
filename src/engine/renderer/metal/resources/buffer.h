#ifndef METAL_BUFFER_H
#define METAL_BUFFER_H

#include "engine/renderer/metal/context/instance.h"

#include "formats/vertex.hpp"

class Buffer {
public:
    // Ideal for index
    Buffer(MTL::Device& device, uint32_t* data, NS::UInteger count);
    // Ideal for vertex, but good luck getting a count out of this.
    Buffer(MTL::Device& device, void* data, uint32_t byteCount);

    ~Buffer();

    MTL::Buffer* buffer;
};

class VertexDescriptor {
public:
    // Creates a default PNU layout
    VertexDescriptor(NS::UInteger bufferIndex);
    ~VertexDescriptor();
    MTL::VertexDescriptor* descriptor;
};

#endif