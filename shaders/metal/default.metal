#include <metal_stdlib>
#include <metal_types.h>
using namespace metal;

struct VertexIn {
    float3 position
    [[attribute(0)]];
    float3 normal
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
    constant float4x4& view [[buffer(1)]],
    constant float4x4& proj [[buffer(2)]],
    constant float4x4& model [[buffer(3)]]
    ) {
    VertexOut out;
    out.position = proj * view * model * float4(in.position, 1.0f);
    out.position.z = (out.position.z + out.position.w) * 0.5;
    out.normal = in.normal;
    out.uv = in.uv;
    return out;
}

fragment float4 fragMain(
    VertexOut in [[stage_in]],
    texture2d<float> tex [[texture(0)]],
    sampler s [[sampler(0)]]
) {
    float d = in.position.z;          // same value the depth test uses
    return float4(pow(d, 50.0), pow(d, 50.0), pow(d, 50.0), 1.0);
}