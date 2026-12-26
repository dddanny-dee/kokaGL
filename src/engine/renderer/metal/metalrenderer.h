#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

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
#include "formats/vertex.hpp"

#include "formats/primitive.hpp"

#include "engine/renderer/uniformbindings.hpp"

#include <vector>   
#include <filesystem>
#include <fstream>
#include <array>

struct PrimitiveHandles {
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

    void Update(uint32_t width, uint32_t height);
    void SetCameraUniforms(const ProgressR::Uniform::Camera& uniform);
    void SetWindowUniforms(const ProgressR::Uniform::Window& uniform);
    void SetLightUniforms(const std::array<ProgressR::Uniform::Light,4>& uniform);

    void BeginFrame();
    void EndFrame();

    PrimitiveHandles AllocatePrimitive(const ProgressR::Primitive::PBR& primitive);
    void EncodePrimitive(const PrimitiveHandles& primitive, const glm::mat4 &modelMat);
    void EndEncode();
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

    std::unique_ptr<Renderpass> primitivePass;
    std::unique_ptr<DepthAttachment> primitiveDepth;
    std::unique_ptr<Renderpass> shadowPass;

    NS::AutoreleasePool* drawPool = nullptr;
    CA::MetalDrawable* windowDrawable = nullptr;
    MTL::CommandBuffer* commandBuffer = nullptr;
    
    MTL::RenderCommandEncoder* primitiveEncoder = nullptr;

    void ReallocateDepthAttatchments(uint32_t width, uint32_t height);
    
    CGSize fbSize = {0,0};
    ProgressR::Uniform::Camera cameraUniform;
    ProgressR::Uniform::Window windowUniform;
    std::array<ProgressR::Uniform::Light, 4> lightUniforms;
};

#endif