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
#include "nlohmann/json.hpp"

class DearUIMetal;

class MetalRenderer {
public:
    MetalRenderer(WindowMetal& window, std::filesystem::path path);

    void AttachUI(DearUIMetal& ui);

    void Init(Model& model);
    
    void Draw(const glm::mat4& view, const glm::mat4& proj, const glm::mat4 model);

    float FbWidth() const;
    float FbHeight() const;

    MetalInstance instance;
    MTL::Device& device;

    std::unique_ptr<Renderpass> defaultpass;
protected:

    std::filesystem::path path;
    std::ifstream file;
    nlohmann::json config;

    std::unique_ptr<Surface> surface;
    std::unique_ptr<DepthAttachment> depth;

    std::unique_ptr<VertexBuffer> vertex;
    std::unique_ptr<Buffer> index;
    std::unique_ptr<Texture> texture;

    std::unique_ptr<Sampler> sampler;
    std::unique_ptr<DepthStencil> dstencil;

    std::unique_ptr<Shader> shader;
    std::unique_ptr<Pipeline> pipeline;

    NS::Error* error = nullptr;
    CGSize fbSize = {0,0};

    DearUIMetal* ui = nullptr;
};

#endif