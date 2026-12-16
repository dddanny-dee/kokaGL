#include <metal_stdlib>
#include <metal_types.h>

using namespace metal;

#include "src/formats/uniforms.hpp"
using namespace ProgressR::Uniform;

struct VertexIn {
    float3 position
    [[attribute(0)]];
    float normal
    [[attribute(1)]];
    float2 uv
    [[attribute(2)]];
};

struct VertexOut {
    float4 position
    [[position]];
    float3 normal;
    float2 uv;
};


vertex VertexOut vertMain(
    VertexIn in [[stage_in]],
    constant float4x4& model [[buffer(1)]],
    constant Camera& camera [[buffer(2)]]
    ) {
    VertexOut out;
    out.position = camera.proj * camera.view * model * float4(in.position, 1.0f);
    out.position.z = (out.position.z + out.position.w) * 0.5;
    out.normal = in.normal;
    out.uv = in.uv;
    return out;
}

fragment float4 fragMain(
    VertexOut in [[stage_in]],
    texture2d<float> tex [[texture(0)]],
    constant Window& window [[buffer(0)]],
    sampler s [[sampler(0)]]
) {
    float cursorNormalizedX = window.cursorX * 2 / window.fbWidth;
    float cursorNormalizedY = window.cursorY * 2 / window.fbHeight;
    float4 texture  = (tex.sample(s, in.uv));
    texture.r *= cursorNormalizedX;
    texture.g *= cursorNormalizedY;
    return texture;
}