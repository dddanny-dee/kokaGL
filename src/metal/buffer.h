#ifndef BUFFER_H
#define BUFFER_H

#include "instance.h"

#include "formats/vertex.hpp"

class Buffer {
public:
    Buffer(MTL::Device& device, VertexFormat::PNUVertex* data, NS::UInteger size);
    Buffer(MTL::Device& device, NS::UInteger* data, NS::UInteger size);

    MTL::Buffer* Get();

    ~Buffer();
private:
    MTL::Buffer* buffer;
};
#endif