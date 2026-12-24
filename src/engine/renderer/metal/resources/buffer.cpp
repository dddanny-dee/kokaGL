#include "buffer.h"

Buffer::Buffer(MTL::Device &device, const uint32_t* data, NS::UInteger count)
{
    buffer = device.newBuffer(data, count * sizeof(uint32_t), MTL::ResourceStorageModeShared);
}

Buffer::Buffer(MTL::Device &device, const void* data, uint32_t byteCount)
{
    buffer = device.newBuffer(data, byteCount, MTL::ResourceStorageModeShared);
}

Buffer::~Buffer()
{
    buffer->release();
}

VertexDescriptor::VertexDescriptor(NS::UInteger bufferIndex)
{
    descriptor = MTL::VertexDescriptor::alloc()->init();

    MTL::VertexAttributeDescriptor* posAttr = descriptor->attributes()->object(0);
    MTL::VertexAttributeDescriptor* normAttr = descriptor->attributes()->object(1);
    MTL::VertexAttributeDescriptor* uvAttr = descriptor->attributes()->object(2);

    posAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    normAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    uvAttr->setFormat(MTL::VertexFormat::VertexFormatFloat2);

    posAttr->setOffset(0);
    normAttr->setOffset(
        sizeof(ProgressR::Vertex::PNU::position)
    );
    uvAttr->setOffset(
        sizeof(ProgressR::Vertex::PNU::position) + sizeof(ProgressR::Vertex::PNU::normal)
    );

    posAttr->setBufferIndex(bufferIndex);
    normAttr->setBufferIndex(bufferIndex);
    uvAttr->setBufferIndex(bufferIndex);

    MTL::VertexBufferLayoutDescriptor* layoutPNU = descriptor->layouts()->object(bufferIndex);
    layoutPNU->setStride(sizeof(ProgressR::Vertex::PNU));
}

VertexDescriptor::~VertexDescriptor()
{
    descriptor->release();
}
