#pragma once

#include <cstdint>
#include <vector>

namespace ProgressR::Shader {

    enum class Resource {
        UniformBuffer,
        StorageBuffer,
        Texture,
        Sampler
    };

    enum class Stage {
        Vertex,
        Fragment
    };

    struct BindingEntry {
        uint32_t slot;
        Resource type;
    };
    
}