#include <metal_stdlib>
#include <metal_types.h>

using namespace metal;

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

vertex VertexOut vertMain(
    VertexIn in [[stage_in]],
    constant float4x4& model [[buffer(1)]],
    constant Camera& camera [[buffer(2)]],
    constant Window& window [[buffer(3)]]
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
    constant Window& window [[buffer(0)]],
    sampler s [[sampler(0)]]
) {
    float4 texture  = (tex.sample(s, in.uv));
    return texture;
}