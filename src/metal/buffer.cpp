#include "buffer.h"

Buffer::Buffer(MTL::Device &device, VertexFormat::PNUVertex* data, NS::UInteger size)
{
    buffer = device.newBuffer(data, size, MTL::ResourceStorageModeShared);
    
    MTL::VertexDescriptor* vertexDescriptor = MTL::VertexDescriptor::alloc()->init();

    MTL::VertexAttributeDescriptor* posAttr = vertexDescriptor->attributes()->object(0);
    MTL::VertexAttributeDescriptor* normAttr = vertexDescriptor->attributes()->object(1);
    MTL::VertexAttributeDescriptor* uvAttr = vertexDescriptor->attributes()->object(2);

    posAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    normAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    uvAttr->setFormat(MTL::VertexFormat::VertexFormatFloat2);

    posAttr->setOffset(0);
    normAttr->setOffset(12);
    uvAttr->setOffset(24);

    posAttr->setBufferIndex(0);
    normAttr->setBufferIndex(0);
    uvAttr->setBufferIndex(0);

    MTL::VertexBufferLayoutDescriptor* layout0 = vertexDescriptor->layouts()->object(0);
    layout0->setStride(sizeof(VertexFormat::PNUVertex));

    
}

Buffer::Buffer(MTL::Device &device, NS::UInteger *data, NS::UInteger size)
{
    buffer = device.newBuffer(data, size, MTL::ResourceStorageModeShared);
}

MTL::Buffer *Buffer::Get()
{
    return buffer;
}

Buffer::~Buffer()
{    
    buffer->release();
}