#include "metalrenderer.h"

#include <cassert>
#include <print>

MetalRenderer::MetalRenderer(WindowMetal &window, std::filesystem::path path)
{
    std::println("(Render) Config file: {}", std::string(path));
    if (!std::filesystem::exists(path)) throw std::runtime_error("(Render) Configuration not found");
    std::ifstream file;
    file.open(path);
    source = nlohmann::ordered_json::parse(file);
    file.close();
    
    device = instance.device;

    shaderPath = std::filesystem::path(source.at("shader_path"));
    windowSurface = std::make_unique<Surface>(*device, window, source.at("layer_count"));
    fbSize = windowSurface->layer->drawableSize();
    vd = std::make_unique<VertexDescriptor>(0);

    LoadShaders();

    LoadSamplers();

    LoadDepthStencil();

    LoadPipelines();

    primitiveDepth = std::make_unique<DepthAttachment>(
        *device,
        fbSize.width,
        fbSize.height,
        MTL::PixelFormatDepth32Float
    );

    primitivePass = std::make_unique<Renderpass>(
        MTL::ClearColor(1.f, 1.f, 1.f, 1.f),
        primitiveDepth->descriptor
    );
}

DrawableHandles MetalRenderer::AllocateDrawable(const ProgressR::Drawable& drawable)
{
    DrawableHandles handles;

    this->vertex.emplace_back(
        std::make_unique<Buffer>(
            *device,
            drawable.geometry.vertices.data(),
            drawable.geometry.vertices.size() * sizeof(ProgressR::Vertex::PNU)
        )
    );
    handles.vertex = static_cast<uint32_t>(this->vertex.size() - 1);

    this->index.emplace_back(
        std::make_unique<Buffer>(
            *device,
            drawable.geometry.indices.data(),
            drawable.geometry.indices.size()
        )
    );
    handles.index = static_cast<uint32_t>(this->index.size() - 1);

    for (auto& texture : drawable.material.textures) {
        const size_t slot = static_cast<size_t>(texture.type);
        if (slot >= handles.texture.size()) {
            continue;
        }

        this->texture.emplace_back(
            std::make_unique<Texture>(
                *device,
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
    windowDrawable = windowSurface->layer->nextDrawable();
    commandBuffer = instance.cmdq->commandBuffer();

    primitivePass->setRenderTarget(windowDrawable);
    primitiveEncoder = commandBuffer->renderCommandEncoder(primitivePass->descriptor);
}

void MetalRenderer::EndFrame()
{
    assert(drawPool != nullptr && "Attempted to delete null command buffer. Maybe missing BeginFrame?");

    commandBuffer->presentDrawable(windowDrawable);
    commandBuffer->commit();
    commandBuffer->waitUntilCompleted();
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

void MetalRenderer::EncodeDrawable(const DrawableHandles &handle, const glm::mat4 &modelMat) {
    assert(primitiveEncoder != nullptr && "Attempted to submit to unititalized encoder. Maybe missing BeginFrame?");

    primitivePass->setDepthAttatchment(primitiveDepth->descriptor);
    const auto& pipelineState = this->pipeline.at(0)->state;
    const auto& shaderBinding = this->shaderBinding.at(0);
    const auto& sampler = this->sampler.at(0);

    primitiveEncoder->setRenderPipelineState(pipelineState);
    primitiveEncoder->setVertexBuffer(this->vertex.at(handle.vertex)->buffer, 0, 0);
    primitiveEncoder->setFragmentTexture(this->texture.at(handle.texture[0])->texture, 0);

    for (const auto& uvb : shaderBinding.vertexUniform) {
        if (uvb.type == BindingSlot::Model) {
            primitiveEncoder->setVertexBytes(&modelMat, sizeof(modelMat), uvb.buffer);       
        } else if (uvb.type == BindingSlot::Camera) {
            primitiveEncoder->setVertexBytes(&cameraUniform, sizeof(cameraUniform), uvb.buffer);
        } else if (uvb.type == BindingSlot::Window) {
            primitiveEncoder->setVertexBytes(&windowUniform, sizeof(windowUniform), uvb.buffer);
        } else if (uvb.type == BindingSlot::Light) {
            primitiveEncoder->setVertexBytes(&lightUniforms, sizeof(lightUniforms), uvb.buffer);
        }
    }

    for (const auto& ufb : shaderBinding.fragmentUniform) {
        if (ufb.type == BindingSlot::Model) {
            primitiveEncoder->setFragmentBytes(&modelMat, sizeof(modelMat), ufb.buffer);       
        } else if (ufb.type == BindingSlot::Camera) {
            primitiveEncoder->setFragmentBytes(&cameraUniform, sizeof(cameraUniform), ufb.buffer);
        } else if (ufb.type == BindingSlot::Window) {
            primitiveEncoder->setFragmentBytes(&windowUniform, sizeof(windowUniform), ufb.buffer);
        } else if (ufb.type == BindingSlot::Light) {
            primitiveEncoder->setFragmentBytes(&lightUniforms, sizeof(lightUniforms), ufb.buffer);
        }
    }

    primitiveEncoder->setFragmentSamplerState(sampler->state, 0);
    primitiveEncoder->setDepthStencilState(depthStencil->state);

    primitiveEncoder->setFrontFacingWinding(MTL::WindingCounterClockwise);
    primitiveEncoder->setCullMode(MTL::CullModeBack);

    primitiveEncoder->drawIndexedPrimitives(
        MTL::PrimitiveTypeTriangle,
        index.at(handle.index).get()->buffer->length() / sizeof(uint32_t),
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

void MetalRenderer::Update(uint32_t width, uint32_t height)
{
    windowSurface->layer->setDrawableSize(CGSize(width, height));

    // ReallocateDepthAttatchments(width, height);
    auto currSize = windowSurface->layer->drawableSize();
    if ((fbSize .width != currSize.width) || (fbSize.height != currSize.height)) {
        fbSize = currSize;
        primitiveDepth = std::make_unique<DepthAttachment>(
            *device,
            fbSize.width,
            fbSize.height,
            MTL::PixelFormatDepth32Float
        );
    }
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

        this->shader.emplace_back(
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

void MetalRenderer::LoadDepthStencil()
{
    this->depthStencil = std::make_unique<DepthStencil>(*device);
}

void MetalRenderer::LoadSamplers()
{
    this->sampler.emplace_back(
        std::make_unique<Sampler>(
            *device
        )
    );
}

void MetalRenderer::ReallocateDepthAttatchments(uint32_t width, uint32_t height)
{
    
}
