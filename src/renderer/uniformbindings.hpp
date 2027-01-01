#pragma once

#include "nlohmann/json.hpp"

#include <array>
#include <cstdint>

enum class BindingSlot : uint32_t
{
    Invalid = 0,
    Model  = 1,
    Camera = 2,
    Window  = 3,
    Light = 4
};

struct UniformBindings {
    BindingSlot type = BindingSlot::Invalid;
    uint32_t buffer = 0;
};

struct ShaderBindings {
    uint32_t vertexStageIn = 0;
    std::array<uint32_t, 3> vertexBuffer = {0,0,0};
    std::array<UniformBindings, 4> vertexUniform;
    std::array<UniformBindings, 4> fragmentUniform;
    std::array<uint32_t, 4> sampler = {0,0,0,0};
};