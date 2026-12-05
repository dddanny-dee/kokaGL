#ifndef RENDERER_H
#define RENDERER_H

#include "window/window.h"

#include "instance.h"

#include "engine/parsers/gltf.h"

// #include "buffer.h"
// #include "pipeline.h"

#include <vector>
#include <memory>
#include <sstream>

class Renderer {
public:
    Renderer(Window& window, NS::UInteger layercount);

    // Query from drawable texture
    float GetFbWidth() const;
    float GetFbHeight() const;

    void Init();

    void Draw(const glm::mat4& view, const glm::mat4& proj);

    /*
    // RGBA, RGB, and HDR preset
    MTL::Texture* CreateTexture();

    // This one will likely have a static, dynamic, and slang preset. Will liekly need complex logic behind the scenes
    MTL::Library* CreateShader();
    // Dawg I have like one pipeline right now lol, maybe a seperate one for depth buffer or some shit
    MTL::RenderPipelineState* CreatePipeline();
    // Also only really need one right now but need to find out how to chain theim into other buffers
    MTL::RenderPassDescriptor& CreateRenderPass();

    void UpdateUniformBlocks();
    
    void Draw(Pipeline& rps, Buffer& vertexBuffer);
    //void DrawInstanced();
    */
private:

    CA::MetalLayer* layer;
    CGSize fbSize;

    MetalInstance instance;

    // testing purposes only
    NS::Error* error = nullptr;
    MTL::RenderPassDescriptor* clearScreen;
    MTL::Buffer* vertexBuffer;
    MTL::Buffer* indexBuffer;
    int size;
    MTL::VertexDescriptor* vertexDesc;
    MTL::RenderPipelineDescriptor* rpsd;
    MTL::RenderPipelineState* rps;

    MTL::Function* vertFn;
    MTL::Function* fragFn;

    /*
        std::vector<std::unique_ptr<Buffer>> vertexBufferList;
        std::vector<std::unique_ptr<Buffer>> indexBufferList;
    */

    /*
    std::vector<std::unique_ptr<Pipeline>> pipelinesList;
    std::vector<std::unique_ptr<Shader*>> shaderList;
    */

};

#endif