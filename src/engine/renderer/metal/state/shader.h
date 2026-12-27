#ifndef METAL_SHADER_H
#define METAL_SHADER_H

#include "engine/renderer/metal/context/instance.h"

#include <filesystem>

class Shader {
public:
    Shader(
        MTL::Device& device,
        std::filesystem::path path,
        const char* fragName,
        const char* vertName,
        NS::Error** error
    );
    
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&&) = delete;
    Shader& operator=(Shader&&) = delete;
    ~Shader();

    MTL::Library* library = nullptr;
    MTL::Function* vert = nullptr;
    MTL::Function* frag = nullptr;
};

#endif
