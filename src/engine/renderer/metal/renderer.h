#ifndef METAL_RENDERER_H
#define METAL_RENDERER_H

#include "engine/scene/scene.h"

#include "engine/renderer/metal/context/surface.h"
#include "engine/renderer/metal/state/renderpass.h"
#include "engine/renderer/metal/resources/buffer.h"
#include "engine/renderer/metal/resources/texture.h"
#include "engine/renderer/metal/state/sampler.h"
#include "engine/renderer/metal/state/shader.h"
#include "engine/renderer/metal/state/pipeline.h"

#include <vector>

class RendererMetal {
public:
    RendererMetal(WindowMetal& window, NS::UInteger layerCount);

    void Init(Model& model);
    
    void Draw(const glm::mat4& view, const glm::mat4& proj);

    float FbWidth() const;
    float FbHeight() const;
    
private:
    MetalInstance instance;
    MTL::Device& device;

    std::unique_ptr<Surface> surface;
    std::unique_ptr<Renderpass> renderpass;

    std::unique_ptr<VertexBuffer> vertex;
    std::unique_ptr<Buffer> index;
    std::unique_ptr<Texture> texture;

    std::unique_ptr<Sampler> sampler;
    std::unique_ptr<Shader> shader;

    std::unique_ptr<Pipeline> pipeline;

    NS::Error* error = nullptr;
    CGSize fbSize = {0,0};
};

#endif