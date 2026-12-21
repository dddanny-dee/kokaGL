#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

#include "engine/renderer/ui.h"
#include "engine/renderer/metal/context/surface.h"
#include "engine/renderer/metal/pass/renderpass.h"
#include "engine/renderer/metal/pass/attachment.h"
#include "engine/renderer/metal/resources/buffer.h"
#include "engine/renderer/metal/resources/texture.h"
#include "engine/renderer/metal/state/sampler.h"
#include "engine/renderer/metal/state/shader.h"
#include "engine/renderer/metal/state/pipeline.h"
#include "engine/renderer/metal/state/depthstencil.h"

#include "formats/uniforms.hpp"

#include "engine/scene/scene.h"

#include "nlohmann/json.hpp"

#include <vector>   
#include <filesystem>
#include <fstream>
#include <array>

enum class BindingSlot : uint32_t
{
    Model  = 1,
    Camera = 2,
    Window  = 3,
    Invalid = 0
};

NLOHMANN_JSON_SERIALIZE_ENUM(BindingSlot, {
    {BindingSlot::Invalid, nullptr},
    {BindingSlot::Camera, "CAMERA"},
    {BindingSlot::Model,  "MODEL"},
    {BindingSlot::Window,  "WINDOW"}
})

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

struct PrimitiveHandles {
    uint32_t vertex = 0;
    uint32_t index = 0;
    std::array<uint32_t, 3> texture = {0,0,0};
};

class MetalRenderer {
public:
    MetalRenderer(WindowMetal& window, std::filesystem::path path);

    PrimitiveHandles AllocatePrimitive(ProgressR::Primitive ::PBR& primitive);

    void BeginFrame();
    void EndFrame();
    
    void EncodePrimitive(
        const PrimitiveHandles& primitive,
        const glm::mat4 &modelMat
    );
    void EndEncode();

    void SetCameraUniforms(const ProgressR::Uniform::Camera& uniform);
    void SetWindowUniforms(const ProgressR::Uniform::Window& uniform);

    float FbWidth() const;
    float FbHeight() const;

    MetalInstance instance;
    MTL::Device& device;

    NS::Error* error = nullptr;

    std::unique_ptr<Renderpass> primitivePass;
    MTL::CommandBuffer* commandBuffer = nullptr;
    MTL::RenderCommandEncoder* primitiveEncoder = nullptr;

private:
    std::filesystem::path path;
    std::ifstream file;
    nlohmann::json source;
    std::filesystem::path shaderPath;

    std::unique_ptr<Surface> windowSurface;
    std::unique_ptr<VertexDescriptor> vd;

    void LoadShaders();
    std::vector<std::unique_ptr<Shader>> shader;
    std::vector<ShaderBindings> shaderBinding;

    void LoadPipelines();
    std::vector<std::unique_ptr<Pipeline>> pipeline;

    void LoadDepthStencil();
    std::unique_ptr<DepthStencil> depthStencil;

    void LoadSamplers();
    std::vector<std::unique_ptr<Sampler>> sampler;


    std::vector<std::unique_ptr<Buffer>> vertex;
    std::vector<std::unique_ptr<Buffer>> index;
    std::vector<std::unique_ptr<Texture>> texture;

    std::unique_ptr<DepthAttachment> primitiveDepth;

    std::unique_ptr<Renderpass> shadowPass;

    NS::AutoreleasePool* drawPool;
    // Window's framebuffer
    CA::MetalDrawable* drawable;

    void UpdateLocals();
    
    CGSize fbSize = {0,0};
    ProgressR::Uniform::Camera cameraUniform;
    ProgressR::Uniform::Window windowUniform;
};

#endif