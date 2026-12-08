#ifndef BUFFER_H
#define BUFFER_H

#include "instance.h"

#include "formats/vertex.hpp"
#include "formats/uniforms.hpp"

namespace MTL {
    class Device;
}

class Buffer {
public:
    Buffer() = default;
    MTL::Buffer* Get();
    ~Buffer();
protected:
    MTL::Buffer* buffer;
};

class VertexBuffer : public Buffer {
    Buffer(MTL::Device& device, VertexFormat::PNUVertex* data, NS::UInteger size);
    Buffer(MTL::Device& device, VertexFormat::PNCUVertex* data, NS::UInteger size);
};

class IndexBuffer : public Buffer {
    Buffer(MTL::Device& device, NS::UInteger* data, NS::UInteger size);
};

class UniformBuffer : public Buffer {
    Buffer(MTL::Device& device, ProgressR::Uniform::Camera* camera, NS::UInteger size);
    Buffer(MTL::Device& device, ProgressR::Uniform::Light* camera, NS::UInteger size);
    Buffer(MTL::Device& device, ProgressR::Uniform::Model* camera, NS::UInteger size);
}

#endif