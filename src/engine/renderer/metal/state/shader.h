#ifndef METAL_SHADER_H
#define METAL_SHADER_H

#include "engine/renderer/metal/context/instance.h"

#include <filesystem>

class Shader {
public:
    // Creates from source
    Shader(
        MTL::Device& device,
        std::filesystem::path shaderPath,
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
