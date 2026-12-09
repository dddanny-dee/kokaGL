#ifndef METAL_SHADER_H
#define METAL_SHADER_H

#include "engine/renderer/metal/context/instance.h"

#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
public:
    Shader(
        MTL::Device& device,
        const char* filepath,
        const char* fragName,
        const char* vertName,
        NS::Error** error
    );
    ~Shader();

    MTL::Library* library = nullptr;
    MTL::Function* vert = nullptr;
    MTL::Function* frag = nullptr;
};

#endif
