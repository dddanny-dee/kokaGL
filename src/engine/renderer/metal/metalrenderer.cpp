#include "metalrenderer.h"

MetalRenderer::MetalRenderer(WindowMetal &window, std::filesystem::path path) : 
device(*instance.device),
file(path)
{
    config = nlohmann::ordered_json::parse(file);
    NS::UInteger layerCount = config.at("layerCount");

    windowSurface = std::make_unique<Surface>(device, window, layerCount);
    fbSize = windowSurface->layer->drawableSize();

    auto shaderPath = std::filesystem::path(config.at("shaderPath"));

    auto cfg = config.at("shaderConfig").at(0);
    std::string name = shaderPath / cfg.at("name");
    std::string vertFn = cfg.at("vertFn");
    std::string fragFn = cfg.at("fragFn");

    shader.emplace_back(
        std::make_unique<Shader>(
            device,
            name.c_str(),
            vertFn.c_str(),
            fragFn.c_str(),
            &error
        )
    );

   primitiveDepth = std::make_unique<DepthAttachment>(
        device,
        fbSize.width,
        fbSize.height,
        MTL::PixelFormatDepth16Unorm
    );

    vd = std::make_unique<VertexDescriptor>(0);

    pipeline = std::make_unique<Pipeline>(
        device,
        MTL::PixelFormatBGRA8Unorm,
        MTL::PixelFormatDepth16Unorm,
        vd->descriptor,
        shader.at(0)->vert,
        shader.at(0)->frag,
        &error
    );

    primitivePass = std::make_unique<Renderpass>(
        MTL::ClearColor(1.f, 1.f, 1.f, 1.f),
        primitiveDepth->descriptor
    );

    sampler = std::make_unique<Sampler>(device);
    depthStencil = std::make_unique<DepthStencil>(device);
}

float MetalRenderer::FbWidth() const
{
    return fbSize.width;
}

float MetalRenderer::FbHeight() const
{
    return fbSize.height;
}

PrimitiveHandles MetalRenderer::AllocatePrimitive(ProgressR::Primitive::PBR& primitive)
{
    PrimitiveHandles handles;

    this->vertex.emplace_back(
        std::make_unique<Buffer>(
            device,
            primitive.vertices.data(),
            primitive.vertices.size() * sizeof(ProgressR::Vertex::PNU)
        )
    );
    handles.vertex = static_cast<uint32_t>(this->vertex.size() - 1);

    this->index.emplace_back(
        std::make_unique<Buffer>(
            device,
            primitive.indices.data(),
            primitive.indices.size()
        )
    );
    handles.index = static_cast<uint32_t>(this->index.size() - 1);

    for (auto& texture : primitive.textures) {
        const size_t slot = static_cast<size_t>(texture.type);
        if (slot >= handles.texture.size()) {
            continue;
        }

        this->texture.emplace_back(
            std::make_unique<Texture>(
                device,
                texture.bytes.data(),
                texture.width,
                texture.height
            )
        );
        handles.texture[slot] = static_cast<uint32_t>(this->texture.size() - 1);
    }

    return handles;
}

void MetalRenderer::BeginFrame()
{
    assert(commandBuffer == nullptr && "Attempted to create new command buffer when not null. Maybe missing EndFrame?");

    drawPool = NS::AutoreleasePool::alloc()->init();
    drawable = windowSurface->layer->nextDrawable();
    commandBuffer = instance.cmdq->commandBuffer();

    primitivePass->setRenderTarget(drawable);
    primitiveEncoder = commandBuffer->renderCommandEncoder(primitivePass->descriptor);
}

void MetalRenderer::EndFrame()
{
    assert(drawPool != nullptr && "Attempted to delete null command buffer. Maybe missing BeginFrame?");

    commandBuffer->presentDrawable(drawable);
    commandBuffer->commit();
    commandBuffer->waitUntilCompleted();
    drawPool->release();

    commandBuffer = nullptr;

    UpdateLocals();
}

void MetalRenderer::EncodePrimitive(
    const PrimitiveHandles &handle,
    const glm::mat4 &modelMat
)
{
    assert(primitiveEncoder != nullptr && "Attempted to submit to unititalized encoder. Maybe missing BeginFrame?");
     
    primitiveEncoder->setRenderPipelineState(pipeline->state);

    primitiveEncoder->setVertexBuffer(this->vertex.at(handle.vertex)->buffer, 0, 0);
    primitiveEncoder->setFragmentTexture(texture.at(handle.texture[0])->texture, 0);
    primitiveEncoder->setVertexBytes(&modelMat, sizeof(glm::mat4), 1);
    primitiveEncoder->setVertexBytes(&cameraUniform, sizeof(cameraUniform), 2);
    primitiveEncoder->setVertexBytes(&windowUniform, sizeof(windowUniform), 3);
    primitiveEncoder->setFragmentBytes(&windowUniform, sizeof(windowUniform), 0);

    primitiveEncoder->setFragmentSamplerState(sampler->state, 0);
    primitiveEncoder->setDepthStencilState(depthStencil->state);

    primitiveEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
    primitiveEncoder->setCullMode(MTL::CullModeBack);

    primitiveEncoder->drawIndexedPrimitives(
        MTL::PrimitiveTypeTriangle,
        index.at(handle.index)->buffer->allocatedSize() / sizeof(uint32_t),
        MTL::IndexTypeUInt32,
        index.at(handle.index)->buffer,
        0
    );
}

void MetalRenderer::EndEncode()
{
    assert(primitiveEncoder != nullptr && "Attempted to end encoding on null. Maybe missing BeginFrame?");

    primitiveEncoder->endEncoding();

    primitiveEncoder = nullptr;
}

void MetalRenderer::SetCameraUniforms(const ProgressR::Uniform::Camera& uniform)
{
    cameraUniform = uniform;
}

void MetalRenderer::SetWindowUniforms(const ProgressR::Uniform::Window& uniform)
{
    windowUniform = uniform;
}

void MetalRenderer::UpdateLocals()
{
    // If different, update the framebuffer size and reallocate the depth attatchments.
    auto currSize = windowSurface->layer->drawableSize();
    if ((fbSize.width != currSize.width) || (fbSize.height != currSize.height)) {
        fbSize = currSize;
        primitiveDepth = std::make_unique<DepthAttachment>(
            device,
            fbSize.width,
            fbSize.height,
            MTL::PixelFormatDepth16Unorm
        );
    }
}