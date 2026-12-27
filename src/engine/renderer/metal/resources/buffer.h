#ifndef METAL_BUFFER_H
#define METAL_BUFFER_H

#include "engine/renderer/metal/context/instance.h"

#include "formats/vertex.hpp"

class Buffer {
public:
    // Ideal for index
    Buffer(MTL::Device& device, const uint32_t* data, NS::UInteger count);
    // Ideal for vertex, but good luck getting a count out of this.
    Buffer(MTL::Device& device, const void* data, uint32_t byteCount);

    Buffer(const Buffer&) = delete;
    Buffer& operator&(const Buffer&) = delete;
    Buffer(Buffer&&) = delete;
    Buffer& operator=(Buffer&&) = delete;
    ~Buffer();

    MTL::Buffer* buffer;
};

class VertexDescriptor {
public:
    // Creates a default PNU layout
    VertexDescriptor(NS::UInteger bufferIndex);

    VertexDescriptor(const VertexDescriptor&) = delete;
    VertexDescriptor& operator=(const VertexDescriptor&) = delete;
    VertexDescriptor(VertexDescriptor&&) = delete;
    VertexDescriptor& operator=(VertexDescriptor&&) = delete;
    ~VertexDescriptor();

    MTL::VertexDescriptor* descriptor;
};

#endif