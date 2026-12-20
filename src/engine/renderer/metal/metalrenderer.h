#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

#include "engine/renderer/ui.h"
#include "engine/scene/scene.h"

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

#include "nlohmann/json.hpp"

#include <vector>
#include <filesystem>
#include <fstream>
#include <array>
#include <cassert>

// Many classes exist just for me to sort out 
// the frequency of which resources bind
// This class is meant to contain the state of the renderer that doesn't 
// change too often, that would be the vertices and indices which change 
// constantly assuming the current render resources are what they want.

struct RendererState {
    uint32_t pass = 0;
    uint32_t pipeline = 0;
    uint32_t depthStectilState = 0;
    uint32_t samplerState = 0;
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
    nlohmann::json config;

    std::unique_ptr<Surface> windowSurface;

    std::unique_ptr<VertexDescriptor> vd;
    std::vector<std::unique_ptr<Shader>> shader;
    std::unique_ptr<Pipeline> pipeline;

    std::vector<std::unique_ptr<Buffer>> vertex;
    std::vector<std::unique_ptr<Buffer>> index;
    std::vector<std::unique_ptr<Texture>> texture;
    
    std::unique_ptr<Sampler> sampler;
    std::unique_ptr<DepthStencil> depthStencil;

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