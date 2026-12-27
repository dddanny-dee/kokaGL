#pragma once

#if !defined(__METAL_VERSION__) 
#include "glm/matrix.hpp"
#include "glm/vec4.hpp"
#endif

namespace ProgressR::Uniform {

#if !defined(__METAL_VERSION__)
using float4x4 = glm::mat4;
using float4 = glm::vec4;
#endif
    struct Camera {
        float4x4 view;
        float4x4 inv_view;
        float4x4 proj;
        float4x4 inv_proj;
    };

    struct Window {
        float time = 0.f;
        float cursorXNorm = 0.f;
        float cursorYNorm = 0.f;
        int32_t fbWidth = 0;
        int32_t fbHeight = 0;
        int32_t shaderControl = 0;
        int32_t pad[2] = {0,0};
    };

    struct Light
    {
        float4 color_draw;
        float4 pos_type;
        float4 orientation_unused;
    };
}