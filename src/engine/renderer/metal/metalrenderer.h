#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

#include "engine/scene/scene.h"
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

#include <vector>
#include <filesystem>
#include <fstream>
#include <array>
#include "nlohmann/json.hpp"

#include "formats/uniforms.hpp"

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

struct DrawableResources {
    uint32_t vertex = 0;
    uint32_t index = 0;
    std::array<uint32_t, 3> texture = {0,0,0};
};

class MetalRenderer {
public:
    MetalRenderer(WindowMetal& window, std::filesystem::path path);

    std::vector<DrawableResources> AllocateModel(Model& model);

    void DrawModel(
        std::vector<DrawableResources>& primitives,
        const glm::mat4& view,
        const glm::mat4& proj,
        const glm::mat4 modelMat
    );

    float FbWidth() const;
    float FbHeight() const;

    MetalInstance instance;
    MTL::Device& device;

protected:

    // Not changeable at runtime yet
    std::filesystem::path path;
    std::ifstream file;
    nlohmann::json config;

    CGSize fbSize = {0,0};

    // Basically never changes, even if the window is resized, so is the drawable
    std::unique_ptr<Surface> surface;

    // Absolutely change per object
    std::vector<std::unique_ptr<VertexBuffer>> vertex;
    std::vector<std::unique_ptr<Buffer>> index;
    std::vector<std::unique_ptr<Texture>> texture;

    std::unique_ptr<VertexBuffer> v;

    // Does not need to change per object.
    std::vector<std::unique_ptr<Renderpass>> pass;
    // TODO: needs to be re-allocated on a size change
    std::vector<std::unique_ptr<DepthAttachment>> depth;
    std::vector<std::unique_ptr<Shader>> shader;
    std::vector<std::unique_ptr<Pipeline>> pipeline;

    // Encoder settings that usually do not need to change
    std::unique_ptr<Sampler> sampler;
    std::unique_ptr<DepthStencil> depthStencil;

    NS::Error* error = nullptr;
};

#endif