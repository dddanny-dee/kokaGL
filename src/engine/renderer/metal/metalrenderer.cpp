#include "metalrenderer.h"

MetalRenderer::MetalRenderer(WindowMetal &window, std::filesystem::path path) : 
device(*instance.device),
file(path)
{
    config = nlohmann::ordered_json::parse(file);
    NS::UInteger layerCount = config.at("layerCount");

    surface = std::make_unique<Surface>(device, window, layerCount);
    fbSize = surface->layer->drawableSize();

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

   depth.emplace_back(
        std::make_unique<DepthAttachment>(
            device,
            fbSize.width,
            fbSize.height,
            MTL::PixelFormatDepth16Unorm
        )
   );

    pass.emplace_back(
        std::make_unique<Renderpass>(
            MTL::ClearColor(1.f, 1.f, 1.f, 1.f),
            depth[0]->descriptor
        )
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

std::vector<DrawableResources> MetalRenderer::AllocateModel(Model &model)
{
    

    std::vector<DrawableResources> resources;
    resources.reserve(model.RenderData()->size());

    // Handles are 1-based so that a zeroed DrawableResources means "unset".
    for (auto& primitive : *model.RenderData()) {

        DrawableResources resource;

        this->vertex.emplace_back(
            std::make_unique<VertexBuffer>(
                device,
                primitive.vertices.data(),
                primitive.vertices.size(),
                0
            )
        );
        resource.vertex = static_cast<uint32_t>(this->vertex.size());

        this->index.emplace_back(
            std::make_unique<Buffer>(
                device,
                primitive.indices.data(),
                primitive.indices.size()
            )
        );
        resource.index = static_cast<uint32_t>(this->index.size());

        // PBRType is the fragment slot: BaseColor 0, ORM 1, Normal 2.
        for (auto& texture : primitive.textures) {
            const size_t slot = static_cast<size_t>(texture.type);
            if (slot >= resource.texture.size()) {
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
            resource.texture[slot] = static_cast<uint32_t>(this->texture.size());
        }

        resources.push_back(resource);
    }

    pipeline.emplace_back(
        std::make_unique<Pipeline>(
            device,
            MTL::PixelFormatBGRA8Unorm,
            MTL::PixelFormatDepth16Unorm,
            vertex[0]->descriptor,
            shader[0]->vert,
            shader[0]->frag,
            &error
        )
    );

    return resources;
}

void MetalRenderer::DrawModel(
    std::vector<DrawableResources>& models,
    const glm::mat4 &view,
    const glm::mat4 &proj,
    const glm::mat4 modelMat
)
{
    NS::AutoreleasePool* drawPool = NS::AutoreleasePool::alloc()->init();

        CA::MetalDrawable* drawable = surface->layer->nextDrawable();
        pass[0]->descriptor->colorAttachments()->object(0)->setTexture(drawable->texture());

        MTL::CommandBuffer* cmdBuffer = instance.cmdq->commandBuffer();        

            MTL::RenderCommandEncoder* cmdEncoder = cmdBuffer->renderCommandEncoder(pass[0]->descriptor);

                cmdEncoder->setRenderPipelineState(pipeline[0]->state);

                cmdEncoder->setFragmentSamplerState(sampler->state, 0);
                cmdEncoder->setFragmentSamplerState(sampler->state, 1);
                cmdEncoder->setFragmentSamplerState(sampler->state, 2);
                cmdEncoder->setDepthStencilState(depthStencil->state);

                for (const auto& model : models) {

                    if (model.vertex == 0 || model.index == 0) {
                        continue;
                    }

                    cmdEncoder->setVertexBuffer(this->vertex.at(model.vertex - 1)->buffer, 0, 0);

                    for (size_t slot = 0; slot < model.texture.size(); ++slot) {
                        const uint32_t handle = model.texture[slot];
                        if (handle == 0) {
                            continue;
                        }
                        cmdEncoder->setFragmentTexture(this->texture.at(handle - 1)->texture, slot);
                    }

                    cmdEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
                    cmdEncoder->setCullMode(MTL::CullModeBack);

                    cmdEncoder->setVertexBytes(&view, sizeof(glm::mat4), 1);
                    cmdEncoder->setVertexBytes(&proj, sizeof(glm::mat4), 2);
                    cmdEncoder->setVertexBytes(&modelMat, sizeof(glm::mat4), 3);

                    cmdEncoder->drawIndexedPrimitives(
                        MTL::PrimitiveType::PrimitiveTypeTriangle,
                        this->index.at(model.index - 1)->count,
                        MTL::IndexType::IndexTypeUInt32,
                        this->index.at(model.index - 1)->buffer,
                        0
                    );
                }

            cmdEncoder->endEncoding();

        cmdBuffer->presentDrawable(drawable);
        cmdBuffer->commit();
        cmdBuffer->waitUntilCompleted();

        fbSize = surface->layer->drawableSize();

    drawPool->release();
}

