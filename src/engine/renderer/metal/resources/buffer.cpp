#include "buffer.h"

Buffer::Buffer(MTL::Device &device, uint32_t* data, NS::UInteger count)
{
    type = BufferType::Index;
    this->count = count;
    buffer = device.newBuffer(data, count * sizeof(uint32_t), MTL::ResourceStorageModeShared);
}

Buffer::Buffer(MTL::Device &device, ProgressR::Uniform::CameraMat* cameraMat)
{
    type = BufferType::CameraMat;
    buffer = device.newBuffer(cameraMat, sizeof(ProgressR::Uniform::CameraMat), MTL::ResourceStorageModeShared);
}

Buffer::Buffer(MTL::Device &device, ProgressR::Uniform::ModelMat* modelMat)
{
    type = BufferType::ModelMat;
    buffer = device.newBuffer(modelMat, sizeof(ProgressR::Uniform::ModelMat), MTL::ResourceStorageModeShared);
}

Buffer::Buffer(MTL::Device &device, ProgressR::Uniform::Light* light)
{
    type = BufferType::Light;
    buffer = device.newBuffer(light, sizeof(ProgressR::Uniform::Light), MTL::ResourceStorageModeShared);
}

Buffer::~Buffer()
{
    buffer->release();
}

VertexBuffer::VertexBuffer(MTL::Device &device, ProgressR::Vertex::PNU* data, NS::UInteger count, NS::UInteger bufferIndex)
{
    type = BufferType::PNU;
    this->count = count;
    buffer = device.newBuffer(data, count * sizeof(ProgressR::Vertex::PNU), MTL::ResourceStorageModeShared);
    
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

VertexBuffer::~VertexBuffer()
{
    descriptor->release();
}
