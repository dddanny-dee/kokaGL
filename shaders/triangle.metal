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

vertex VertexOut vertexMain(
    VertexIn in [[stage_in]],
    constant float4x4& view [[buffer(1)]],
    constant float4x4& proj [[buffer(2)]]
    ) {
    VertexOut out;
    out.position = proj * view * float4(in.position, 1.0f);
    out.position.z = (out.position.z + out.position.w) * 0.5;
    return out;
}

fragment float4 fragMain(VertexOut in [[stage_in]]) {
    return float4 {0.f,0.f,0.f,1.f};
}