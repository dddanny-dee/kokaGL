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
    out.normal = in.normal;
    out.uv = in.uv;
    return out;
}

fragment float4 fragMain(
    VertexOut in [[stage_in]],
    texture2d<float> tex [[texture(0)]],
    depth2d<float> shadow [[texture(1)]],
    sampler s [[sampler(0)]],
    constant Window& window [[buffer(0)]]
) {
    float2 pixel = in.position.xy;

    if (window.shaderControl == 0) {
        if (pixel.x < 512 && pixel.y < 512) {
            float depth = shadow.sample(s, pixel / 512.0);
            return float4(float3(pow(depth, 50.0)), 1.0);
        }
    }

    float4 combined  = (tex.sample(s, in.uv));
    return combined;
}