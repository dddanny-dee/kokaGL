#include "renderer.h"

RendererMetal::RendererMetal(WindowMetal &window, NS::UInteger layerCount) : 
device(*instance.device)
{
    surface = std::make_unique<Surface>(device, window, 2);
    fbSize = surface->layer->drawableSize();
}

float RendererMetal::FbWidth() const
{
    return fbSize.width;
}

float RendererMetal::FbHeight() const
{
    return fbSize.height;
}

void RendererMetal::Init(Model& model)
{

    renderpass = std::make_unique<Renderpass>(MTL::ClearColor(1.f, 1.f, 1.f, 1.f));

    std::vector<ProgressR::Vertex::PNU>& vertices = model.RenderData()[0][0].vertices;
    std::vector<uint32_t>& indices = model.RenderData()[0][0].indices;
    ProgressR::Texture::PBRImage& image = model.RenderData()[0][0].textures[0];

    vertex = std::make_unique<VertexBuffer>(device, vertices.data(), vertices.size(), 0);
    index = std::make_unique<Buffer>(device, indices.data(), indices.size());
    texture = std::make_unique<Texture>(device, image.bytes.data(), image.height, image.width);
    sampler = std::make_unique<Sampler>(device);


    shader = std::make_unique<Shader>(
        device, 
        "shaders/default.metal",
        "vertMain",
        "fragMain",
        &error
    );

    pipeline = std::make_unique<Pipeline>(
        device,
        MTL::PixelFormatBGRA8Unorm,
        vertex->descriptor,
        shader->vert,
        shader->frag,
        &error
    );
}

void RendererMetal::Draw(const glm::mat4& view, const glm::mat4& proj)
{
    NS::AutoreleasePool* drawPool = NS::AutoreleasePool::alloc()->init();

        CA::MetalDrawable* mainDrawable = surface->layer->nextDrawable();
        renderpass->descriptor->colorAttachments()->object(0)->setTexture(mainDrawable->texture());

        MTL::CommandBuffer* cmdBuffer = instance.cmdq->commandBuffer();

            MTL::RenderCommandEncoder* cmdEncoder = cmdBuffer->renderCommandEncoder(renderpass->descriptor);

                cmdEncoder->setRenderPipelineState(pipeline->state);
                cmdEncoder->setVertexBuffer(vertex->buffer, 0, 0);
                cmdEncoder->setVertexBytes(&view, sizeof(glm::mat4), 1);
                cmdEncoder->setVertexBytes(&proj, sizeof(glm::mat4), 2);
                cmdEncoder->setFragmentTexture(texture.get()->texture, 0);
                cmdEncoder->setFragmentSamplerState(sampler->state, 0);
                cmdEncoder->setCullMode(MTL::CullModeFront);

                cmdEncoder->drawIndexedPrimitives(
                    MTL::PrimitiveType::PrimitiveTypeTriangle,
                    index->count,
                    MTL::IndexType::IndexTypeUInt32,
                    index->buffer,
                    0
                );

            cmdEncoder->endEncoding();

        cmdBuffer->presentDrawable(mainDrawable);
        cmdBuffer->commit();
        cmdBuffer->waitUntilCompleted();

        fbSize = surface->layer->drawableSize();

    drawPool->release();
}

