#include "renderer.h"

Renderer::Renderer(Window &window, NS::UInteger layercount)
{
    layer = static_cast<CA::MetalLayer*>(window.GetMetalLayer());
    layer->setDevice(instance.device);

    layer->setMaximumDrawableCount(2);
    layer->setPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm);
    layer->setWantsExtendedDynamicRangeContent(false);

    // TODO: This is only set once.
    fbSize = layer->drawableSize();
}

float Renderer::GetFbWidth() const
{
    return fbSize.width;
}

float Renderer::GetFbHeight() const
{
    return fbSize.height;
}

void Renderer::Init()
{
    clearScreen = MTL::RenderPassDescriptor::alloc()->init();
    clearScreen->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
    clearScreen->colorAttachments()->object(0)->setClearColor(MTL::ClearColor(1.5f,1.5f,1.5f,1.5f));

    ParseGLTF parser("assets/models/pbr_chest.glb");

    vertexBuffer = instance.device->newBuffer(
        parser.data[0].vertices.data(),
        sizeof(ProgressR::PNUVertex) * parser.data[0].vertices.size(),
        MTL::ResourceStorageModeShared
    );

    MTL::VertexDescriptor* vertexDescriptor = MTL::VertexDescriptor::alloc()->init();

    MTL::VertexAttributeDescriptor* posAttr = vertexDescriptor->attributes()->object(0);
    posAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    posAttr->setOffset(0);
    posAttr->setBufferIndex(0);

    MTL::VertexAttributeDescriptor* normAttr = vertexDescriptor->attributes()->object(1);
    normAttr->setFormat(MTL::VertexFormat::VertexFormatFloat3);
    normAttr->setOffset(12);
    normAttr->setBufferIndex(0);
    
    MTL::VertexAttributeDescriptor* uvAttr = vertexDescriptor->attributes()->object(2);
    uvAttr->setFormat(MTL::VertexFormat::VertexFormatFloat2);
    uvAttr->setOffset(24);
    uvAttr->setBufferIndex(0);

    MTL::VertexBufferLayoutDescriptor* layout0 = vertexDescriptor->layouts()->object(0);
    layout0->setStride(sizeof(ProgressR::PNUVertex));

    indexBuffer = instance.device->newBuffer(
        parser.data[0].indices.data(),
        sizeof(unsigned int) * parser.data[0].indices.size(),
        MTL::ResourceStorageModeShared
    );

    size = parser.data[0].indices.size();

    std::ifstream file("shaders/triangle.metal");
    std::stringstream ss;
    ss << file.rdbuf();
    std::string src = ss.str();

    NS::Error* error = nullptr;
    MTL::Library* library = instance.device->newLibrary(
        NS::String::string(src.c_str(), NS::UTF8StringEncoding), nullptr, &error);
    if (!library) {
        std::cerr << error->localizedDescription()->utf8String() << std::endl;
    }

    vertFn = library->newFunction(NS::String::string("vertexMain", NS::UTF8StringEncoding));
    fragFn = library->newFunction(NS::String::string("fragMain", NS::UTF8StringEncoding));

    rpsd = MTL::RenderPipelineDescriptor::alloc()->init();
    rpsd->setVertexDescriptor(vertexDescriptor);
    rpsd->setVertexFunction(vertFn);
    rpsd->setFragmentFunction(fragFn);
    rpsd->colorAttachments()->object(0)->setPixelFormat(MTL::PixelFormatBGRA8Unorm);

    rps = instance.device->newRenderPipelineState(rpsd, &error);
}

void Renderer::Draw(const glm::mat4& view, const glm::mat4& proj)
{
    NS::AutoreleasePool* drawPool = NS::AutoreleasePool::alloc()->init();

        CA::MetalDrawable* mainDrawable = layer->nextDrawable();
        clearScreen->colorAttachments()->object(0)->setTexture(mainDrawable->texture());

        MTL::CommandBuffer* cmdBuffer = instance.cmdq->commandBuffer();

            MTL::RenderCommandEncoder* cmdEncoder = cmdBuffer->renderCommandEncoder(clearScreen);

                cmdEncoder->setRenderPipelineState(rps);
                cmdEncoder->setVertexBuffer(vertexBuffer, 0, 0);
                cmdEncoder->setVertexBytes(&view, sizeof(glm::mat4), 1);
                cmdEncoder->setVertexBytes(&proj, sizeof(glm::mat4), 2);

                cmdEncoder->drawIndexedPrimitives(
                    MTL::PrimitiveType::PrimitiveTypeTriangle,
                    size,
                    MTL::IndexType::IndexTypeUInt32,
                    indexBuffer,
                    0
                );

            cmdEncoder->endEncoding();

        cmdBuffer->presentDrawable(mainDrawable);
        cmdBuffer->commit();
        cmdBuffer->waitUntilCompleted();

    drawPool->release();
}

