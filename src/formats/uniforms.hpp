#pragma once

namespace ProgressR::Uniform {
    struct CameraMat {
        glm::mat4 view;
        glm::mat4 proj;
        glm::mat4 inv_view;
        glm::mat4 inv_proj;
    };

    struct ModelMat {
        glm::mat4 model;
    };
    
    struct Window {
        glm::f32 time;
        glm::f32 cursorx;
        glm::f32 cursory;
        glm::f32 pad;
    };

    struct Light
    {
        glm::vec4 color_draw;
        glm::vec4 pos_type;
        glm::vec4 orientation_unused;
    };
}