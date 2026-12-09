#ifndef METAL_BUFFER_H
#define METAL_BUFFER_H

#include "engine/renderer/metal/context/instance.h"

#include "formats/vertex.hpp"
#include "formats/uniforms.hpp"

enum class BufferType {
    PNU,
    PNCU,
    Index,
    ModelMat,
    CameraMat,
    Light
};

class Buffer {
public:
    Buffer() = default;

    Buffer(MTL::Device& device, uint32_t* data, NS::UInteger count);

    Buffer(MTL::Device& device, ProgressR::Uniform::CameraMat* cameraMat);
    Buffer(MTL::Device& device, ProgressR::Uniform::ModelMat* modelMat);

    Buffer(MTL::Device& device, ProgressR::Uniform::Light* light);

    virtual ~Buffer();

    BufferType type;
    NS::UInteger count = 1;
    MTL::Buffer* buffer = nullptr;
};

class VertexBuffer : public Buffer {
public:
    VertexBuffer(MTL::Device& device, ProgressR::Vertex::PNU* data, NS::UInteger count, NS::UInteger bufferIndex);
    // VertexBuffer(MTL::Device& device, ProgressR::Vertex::PNCU* data, NS::UInteger size);
    ~VertexBuffer();

    MTL::VertexDescriptor* descriptor = nullptr;
};

#endif