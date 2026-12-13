#include "metalrenderer.h"

MetalRenderer::MetalRenderer(WindowMetal &window, std::filesystem::path path) : 
device(*instance.device),
file(path)
{
    config = nlohmann::ordered_json::parse(file);
    NS::UInteger layerCount = config.at("layerCount");

    surface = std::make_unique<Surface>(device, window, layerCount);
    fbSize = surface->layer->drawableSize();
}

float MetalRenderer::FbWidth() const
{
    return fbSize.width;
}

float MetalRenderer::FbHeight() const
{
    return fbSize.height;
}

void MetalRenderer::Init(Model& model)
{

    auto shaderPath = std::filesystem::path(config.at("shaderPath"));

    auto cfg = config.at("shaderConfig").at(0);
    std::string name = shaderPath / cfg.at("name");
    std::string vertFn = cfg.at("vertFn");
    std::string fragFn = cfg.at("fragFn");

    shader = std::make_unique<Shader>(
        device,
        name.c_str(),
        vertFn.c_str(),
        fragFn.c_str(),
        &error
    );

    std::vector<ProgressR::Vertex::PNU>& vertices = model.RenderData()[0][0].vertices;
    std::vector<uint32_t>& indices = model.RenderData()[0][0].indices;
    ProgressR::Texture::PBRImage& image = model.RenderData()[0][0].textures[0];

   depth = std::make_unique<DepthAttachment>(
        device,
        fbSize.width,
        fbSize.height,
        MTL::PixelFormatDepth16Unorm
    );

    vertex = std::make_unique<VertexBuffer>(device, vertices.data(), vertices.size(), 0);
    index = std::make_unique<Buffer>(device, indices.data(), indices.size());
    texture = std::make_unique<Texture>(device, image.bytes.data(), image.height, image.width);
    sampler = std::make_unique<Sampler>(device);
    dstencil = std::make_unique<DepthStencil>(device);

    pipeline = std::make_unique<Pipeline>(
        device,
        MTL::PixelFormatBGRA8Unorm,
        MTL::PixelFormatDepth16Unorm,
        vertex->descriptor,
        shader->vert,
        shader->frag,
        &error
    );

    defaultpass = std::make_unique<Renderpass>(MTL::ClearColor(1.f, 1.f, 1.f, 1.f));
    defaultpass->setDepthAttatchment(depth->descriptor);
}

void MetalRenderer::AttachUI(DearUIMetal& ui)
{
    ui.rpd = defaultpass->descriptor;
    this->ui = &ui;
}

void MetalRenderer::Draw(const glm::mat4 &view, const glm::mat4 &proj, const glm::mat4 model)
{
    NS::AutoreleasePool* drawPool = NS::AutoreleasePool::alloc()->init();

        CA::MetalDrawable* drawable = surface->layer->nextDrawable();
        defaultpass->descriptor->colorAttachments()->object(0)->setTexture(drawable->texture());

        MTL::CommandBuffer* cmdBuffer = instance.cmdq->commandBuffer();        

            MTL::RenderCommandEncoder* cmdEncoder = cmdBuffer->renderCommandEncoder(defaultpass->descriptor);

                cmdEncoder->setRenderPipelineState(pipeline->state);
                cmdEncoder->setVertexBuffer(vertex->buffer, 0, 0);
                cmdEncoder->setFragmentTexture(texture.get()->texture, 0);
                cmdEncoder->setFragmentSamplerState(sampler->state, 0);
                cmdEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
                cmdEncoder->setCullMode(MTL::CullModeBack);
                cmdEncoder->setDepthStencilState(dstencil->state);

                cmdEncoder->setVertexBytes(&view, sizeof(glm::mat4), 1);
                cmdEncoder->setVertexBytes(&proj, sizeof(glm::mat4), 2);
                cmdEncoder->setVertexBytes(&model, sizeof(glm::mat4), 3);

                cmdEncoder->drawIndexedPrimitives(
                    MTL::PrimitiveType::PrimitiveTypeTriangle,
                    index->count,
                    MTL::IndexType::IndexTypeUInt32,
                    index->buffer,
                    0
                );

                if (ui) {
                    ui->NewFrame();
                    ui->Begin();
                    ui->EndFrame();
                    ImGui_ImplMetal_RenderDrawData(ui->DrawData(), cmdBuffer, cmdEncoder);
                }

            cmdEncoder->endEncoding();

        cmdBuffer->presentDrawable(drawable);
        cmdBuffer->commit();
        cmdBuffer->waitUntilCompleted();

        fbSize = surface->layer->drawableSize();

    drawPool->release();
}

