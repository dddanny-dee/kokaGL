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
        float4x4 proj;
        float4x4 inv_view;
        float4x4 inv_proj;
    };

    struct Window {
        float cursorX;
        float cursorY;
        uint32_t time;
        uint32_t shaderControl;
        float fbWidth;
        float fbHeight;
        uint32_t pad[2];
    };

    struct Light
    {
        float4 color_draw;
        float4 pos_type;
        float4 orientation_unused;
    };
}