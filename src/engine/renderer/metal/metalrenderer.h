#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

#include "engine/renderer/metal/context/surface.h"
#include "engine/renderer/metal/pass/renderpass.h"
#include "engine/renderer/metal/pass/depthattachment.h"
#include "engine/renderer/metal/resources/buffer.h"
#include "engine/renderer/metal/resources/texture.h"
#include "engine/renderer/metal/state/sampler.h"
#include "engine/renderer/metal/state/shader.h"
#include "engine/renderer/metal/state/pipeline.h"
#include "engine/renderer/metal/state/depthstencil.h"

#include "formats/uniforms.hpp"

#include "formats/drawable.hpp"

#include "engine/renderer/uniformbindings.hpp"

#include <vector>   
#include <filesystem>
#include <fstream>
#include <array>

struct DrawableHandles {
    uint32_t vertex = 0;
    uint32_t index = 0;
    std::array<uint32_t, 3> texture = {0,0,0};
};

class MetalRenderer {
public:
    friend class DearUIMetal;
    MetalRenderer(WindowMetal& window, std::filesystem::path path);

    MetalRenderer(const MetalRenderer&) = delete;
    MetalRenderer& operator=(const MetalRenderer&) = delete;
    MetalRenderer(MetalRenderer&&) = delete;
    MetalRenderer& operator=(MetalRenderer&&) = delete;
    ~MetalRenderer() = default;

    void Update(int32_t fbWidth, int32_t fbHeight);
    
    void SetCameraUniforms(const ProgressR::Uniform::Camera& uniform);
    void SetWindowUniforms(const ProgressR::Uniform::Window& uniform);
    void SetLightUniforms(const std::array<ProgressR::Uniform::Light,4>& uniform);

    void BeginFrame();
    void EndFrame();

    DrawableHandles AllocateDrawable(const ProgressR::Drawable& drawable);
    
    void BeginShadowPass();
    void EncodeShadowPass(const DrawableHandles& handle, const glm::mat4 &modelMat);
    void EndShadowPass();

    void BeginMainPass();
    void EncodeMainPass(const DrawableHandles& handle, const glm::mat4 &modelMat);
    void EndMainPass();
private:
    std::filesystem::path path;
    nlohmann::json source;
    std::filesystem::path shaderPath;
    
    MetalInstance instance;
    MTL::Device* device;
    NS::Error* error = nullptr;

    std::unique_ptr<Surface> windowSurface;
    std::unique_ptr<VertexDescriptor> vd;

    void LoadShaders();
    std::vector<std::unique_ptr<Shader>> shaders;
    std::vector<ShaderBindings> shaderBinding;

    // void LoadPipelines();
    // std::vector<std::unique_ptr<Pipeline>> pipeline;

    std::unique_ptr<DepthStencil> depthStencil;
    std::unique_ptr<Sampler> sampler;

    std::vector<std::unique_ptr<Buffer>> vertex;
    std::vector<std::unique_ptr<Buffer>> index;
    std::vector<std::unique_ptr<Texture>> texture;

    std::unique_ptr<Pipeline> shadowPipeline;
    std::unique_ptr<Renderpass> shadowPass;
    std::unique_ptr<DepthAttachment> shadowDepth;

    std::unique_ptr<Pipeline> mainPipeline;
    std::unique_ptr<Renderpass> mainPass;
    std::unique_ptr<DepthAttachment> mainDepth;

    NS::AutoreleasePool* drawPool = nullptr;
    CA::MetalDrawable* windowDrawable = nullptr;
    MTL::CommandBuffer* commandBuffer = nullptr;    
    MTL::RenderCommandEncoder* mainEncoder = nullptr;
    MTL::RenderCommandEncoder* shadowEncoder = nullptr;
    
    CGSize fbSize = {0,0};
    ProgressR::Uniform::Camera cameraUniform;
    ProgressR::Uniform::Window windowUniform;
    std::array<ProgressR::Uniform::Light, 4> lightUniforms;
};
#endif