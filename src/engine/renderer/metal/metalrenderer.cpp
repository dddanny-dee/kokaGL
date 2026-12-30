#include "metalrenderer.h"

#include <cassert>
#include <print>

MetalRenderer::MetalRenderer(WindowMetal &window, std::filesystem::path path)
{
    device = instance.device;

    std::println("(Render) Config file: {}", std::string(path));
    if (!std::filesystem::exists(path)) throw std::runtime_error("(Render) Configuration not found");
    std::ifstream file;
    file.open(path);
    source = nlohmann::ordered_json::parse(file);
    file.close();
    shaderPath = std::filesystem::path(source.at("shader_path"));
    windowSurface = std::make_unique<Surface>(*device, window, source.at("layer_count"));
    fbSize = windowSurface->layer->drawableSize();

    LoadShaders();

    vd = std::make_unique<VertexDescriptor>(0);

    shadowPipeline = std::make_unique<Pipeline>(
        MTL::PixelFormatDepth32Float,
        vd->descriptor,
        shaders.at(0)->vert,
        shaders.at(0)->frag,
        *device,
        &error
    );

    shadowPass = std::make_unique<Renderpass>(0, MTL::ClearColor(1.f,0.f,1.f,1.f));

    shadowDepth = std::make_unique<DepthAttachment>(
        MTL::TextureUsageRenderTarget,
        MTL::StorageModePrivate,
        MTL::PixelFormatDepth32Float,
        2048,
        2048,
        *device        
    );

    mainPipeline = std::make_unique<Pipeline>(
        MTL::PixelFormatBGRA8Unorm,
        MTL::PixelFormatDepth32Float,
        vd->descriptor,
        shaders.at(1)->vert,
        shaders.at(1)->frag,
        *device,
        &error
    );

    mainPass = std::make_unique<Renderpass>(0,  MTL::ClearColor(0.5f,0.f,0.5f,1.f));

    mainDepth = std::make_unique<DepthAttachment>(
        MTL::TextureUsageRenderTarget,
        MTL::StorageModeMemoryless,
        MTL::PixelFormatDepth32Float,
        fbSize.width,
        fbSize.height,
        *device
    );

    sampler = std::make_unique<Sampler>(*device);
    depthStencil = std::make_unique<DepthStencil>(*device);
}

void MetalRenderer::Update(int32_t fbWidth, int32_t fbHeight)
{
    CGSize size = CGSizeMake(fbWidth, fbHeight);
    if (CGSizeEqualToSize(size, fbSize)) return;
    fbSize = size;

    windowSurface->layer->setDrawableSize(size);
    mainDepth->Resize(fbWidth, fbHeight);
}

void MetalRenderer::SetCameraUniforms(const ProgressR::Uniform::Camera &uniform)
{
    cameraUniform = uniform;
}

void MetalRenderer::SetWindowUniforms(const ProgressR::Uniform::Window& uniform)
{
    windowUniform = uniform;
}

void MetalRenderer::SetLightUniforms(const std::array<ProgressR::Uniform::Light,4>& uniform)
{
    lightUniforms = uniform;
}

void MetalRenderer::BeginFrame()
{
    assert(commandBuffer == nullptr && "Attempted to create new command buffer when not null. Maybe missing EndFrame?");

    drawPool = NS::AutoreleasePool::alloc()->init();
    windowDrawable = windowSurface->layer->nextDrawable();
    commandBuffer = instance.cmdq->commandBuffer();
}

void MetalRenderer::EndFrame()
{
    assert(drawPool != nullptr && "Attempted to delete null command buffer. Maybe missing BeginFrame?");

    commandBuffer->presentDrawable(windowDrawable);
    commandBuffer->commit();
    drawPool->release();

    commandBuffer = nullptr;
}

NLOHMANN_JSON_SERIALIZE_ENUM(BindingSlot, {
    {BindingSlot::Invalid, nullptr},
    {BindingSlot::Camera, "CAMERA"},
    {BindingSlot::Model, "MODEL"},
    {BindingSlot::Window, "WINDOW"},
    {BindingSlot::Light, "LIGHTS"}
})

DrawableHandles MetalRenderer::AllocateDrawable(const ProgressR::Drawable& drawable)
{
    DrawableHandles handles;

    this->vertexBuffer.emplace_back(
        std::make_unique<Buffer>(
            *device,
            drawable.geometry.vertices.data(),
            drawable.geometry.vertices.size() * sizeof(ProgressR::Vertex::PNU)
        )
    );
    handles.vertex = static_cast<uint32_t>(this->vertexBuffer.size() - 1);

    indexBuffer.emplace_back(
        std::make_unique<Buffer>(
            *device,
            drawable.geometry.indices.data(),
            drawable.geometry.indices.size()
        )
    );
    handles.index = static_cast<uint32_t>(indexBuffer.size() - 1);

    for (auto& texture : drawable.material.textures) {
        const size_t slot = static_cast<size_t>(texture.type);
        if (slot >= handles.texture.size()) {
            continue;
        }

        texturePool.emplace_back(
            std::make_unique<Texture>(
                MTL::TextureUsageShaderRead,
                MTL::StorageModeShared,
                MTL::PixelFormatRGBA8Unorm,
                texture.width,
                texture.height,
                *device
            )
        );
        texturePool.back().get()->LoadImage(texture.bytes.data());

        handles.texture[slot] = static_cast<uint32_t>(texturePool.size() - 1);
    }

    return handles;
}

void MetalRenderer::BeginShadowPass()
{
    shadowPass->SetDepthAttatchment(shadowDepth->descriptor);
    shadowEncoder = commandBuffer->renderCommandEncoder(shadowPass->descriptor);
}

void MetalRenderer::EncodeShadowPass(const DrawableHandles &handle, const glm::mat4 &modelMat)
{
    shadowPass->SetDepthAttatchment(shadowDepth->descriptor);

    shadowEncoder->setRenderPipelineState(shadowPipeline->state);
    shadowEncoder->setVertexBuffer(vertexBuffer.at(handle.vertex)->buffer, 0, 0);

    shadowEncoder->setVertexBytes(&modelMat, sizeof(modelMat), 1);
    shadowEncoder->setVertexBytes(&cameraUniform, sizeof(cameraUniform), 1);

    shadowEncoder->setDepthStencilState(depthStencil->state);
    shadowEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
    shadowEncoder->setCullMode(MTL::CullModeBack);
    
    shadowEncoder->drawIndexedPrimitives(
        MTL::PrimitiveTypeTriangle,
        indexBuffer.at(handle.index).get()->buffer->length() / sizeof(uint32_t),
        MTL::IndexTypeUInt32,
        indexBuffer.at(handle.index)->buffer,
        0
    );
}

void MetalRenderer::EndShadowPass()
{
    shadowEncoder->endEncoding();
}

void MetalRenderer::BeginMainPass()
{
    mainPass->SetDepthAttatchment(mainDepth->descriptor);
    mainPass->SetRenderTarget(0, windowDrawable->texture());
    mainEncoder = commandBuffer->renderCommandEncoder(mainPass->descriptor);
}

void MetalRenderer::EncodeMainPass(const DrawableHandles &handle, const glm::mat4 &modelMat) {
    
    mainPass->SetDepthAttatchment(mainDepth->descriptor);

    const auto& shaderBinding = this->shaderBinding.at(0);
    const auto& sampler = this->sampler;

    mainEncoder->setRenderPipelineState(mainPipeline->state);
    mainEncoder->setVertexBuffer(vertexBuffer.at(handle.vertex)->buffer, 0, 0);
    mainEncoder->setFragmentTexture(texturePool.at(handle.texture[0])->texture, 0);

    // ONLY valid if shadowpass ran.
    mainEncoder->setFragmentTexture(shadowDepth->DepthTexture(), 1);

    for (const auto& uvb : shaderBinding.vertexUniform) {
        if (uvb.type == BindingSlot::Model) {   
            mainEncoder->setVertexBytes(&modelMat, sizeof(modelMat), uvb.buffer);       
        } else if (uvb.type == BindingSlot::Camera) {
            mainEncoder->setVertexBytes(&cameraUniform, sizeof(cameraUniform), uvb.buffer);
        } else if (uvb.type == BindingSlot::Window) {
            mainEncoder->setVertexBytes(&windowUniform, sizeof(windowUniform), uvb.buffer);
        } else if (uvb.type == BindingSlot::Light) {
            mainEncoder->setVertexBytes(&lightUniforms, sizeof(lightUniforms), uvb.buffer);
        }
    }

    for (const auto& ufb : shaderBinding.fragmentUniform) {
        if (ufb.type == BindingSlot::Model) {
            mainEncoder->setFragmentBytes(&modelMat, sizeof(modelMat), ufb.buffer);       
        } else if (ufb.type == BindingSlot::Camera) {
            mainEncoder->setFragmentBytes(&cameraUniform, sizeof(cameraUniform), ufb.buffer);
        } else if (ufb.type == BindingSlot::Window) {
            mainEncoder->setFragmentBytes(&windowUniform, sizeof(windowUniform), ufb.buffer);
        } else if (ufb.type == BindingSlot::Light) {
            mainEncoder->setFragmentBytes(&lightUniforms, sizeof(lightUniforms), ufb.buffer);
        }
    }



    mainEncoder->setFragmentSamplerState(sampler->state, 0);
    mainEncoder->setFragmentSamplerState(sampler->state, 1);
    mainEncoder->setDepthStencilState(depthStencil->state);

    mainEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
    mainEncoder->setCullMode(MTL::CullModeBack);

    mainEncoder->drawIndexedPrimitives(
        MTL::PrimitiveTypeTriangle,
        indexBuffer.at(handle.index).get()->buffer->length() / sizeof(uint32_t),
        MTL::IndexTypeUInt32,
        indexBuffer.at(handle.index)->buffer,
        0
    );
}

void MetalRenderer::EndMainPass()
{
    mainEncoder->endEncoding();
}

void MetalRenderer::LoadShaders()
{
    for (const auto& shader : source.at("shaders"))
    {
        ShaderBindings shaderBinding;
        std::string name = (shaderPath / shader.at("name").get<std::string>()).string();
        if (!std::filesystem::exists(name)) std::println("(Render) Shader source doesn't exist: {}", name);
        std::string vertFn = shader.at("vertex_function");
        std::string fragFn = shader.at("fragment_function");
        shaderBinding.vertexStageIn = shader.at("vertex_stage_in");
        const auto& vertexUniform = shader.at("vertex_uniforms");
        for (size_t i = 0; i < vertexUniform.size(); ++i)
        {
            auto type = vertexUniform[i].at("type").get<BindingSlot>();
            uint32_t buffer = vertexUniform[i].at("buffer");
            shaderBinding.vertexUniform.at(i) = {type, buffer};
        }
        const auto& fragmentUniform = shader.at("fragment_uniforms");
        for (size_t i = 0; i < fragmentUniform.size(); ++i)
        {
            auto type = fragmentUniform[i].at("type").get<BindingSlot>();
            uint32_t buffer = fragmentUniform[i].at("buffer");
            shaderBinding.fragmentUniform.at(i) = {type, buffer};
        }

        this->shaderBinding.push_back(shaderBinding);

        this->shaders.emplace_back(
            std::make_unique<Shader>(
                *device,
                name.c_str(),
                vertFn.c_str(),
                fragFn.c_str(),
                &error
            )
        );
    }
}

/*
void MetalRenderer::LoadPipelines()
{
    for (const auto& pipeline : source.at("pipelines")) {

        auto cpf = MTL::PixelFormat::PixelFormatBGRA8Unorm;
        auto dpf = MTL::PixelFormat::PixelFormatDepth32Float;
        auto& shader = this->shader.at(pipeline.at("shader"));

        if (pipeline.at("color_pixel_format") != "CPF_SDR") cpf = MTL::PixelFormat::PixelFormatRGBA16Float;
        if (pipeline.at("depth_pixel_format") != "DPF_HIGH") dpf = MTL::PixelFormat::PixelFormatDepth16Unorm;

        this->pipeline.emplace_back(
            std::make_unique<Pipeline>(
                *device,
                cpf,
                dpf,
                vd->descriptor,
                shader->vert,
                shader->frag,
                &error
            )
        );
    }
}
*/