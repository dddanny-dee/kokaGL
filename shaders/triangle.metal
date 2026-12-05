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

vertex VertexOut vertexMain(VertexIn in [[stage_in]]) {
    VertexOut out;
    out.position = float4(in.position, 1.0f);
    return out;
}

fragment float4 fragMain(VertexOut in [[stage_in]]) {
    return float4 {0.f,0.f,0.f,1.f};
}