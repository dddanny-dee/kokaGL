#ifndef RENDERER_H
#define RENDERER_H

#include "window.h"
#include "instance.h"

#include "formats/renderformat.hpp"

class Renderer {
public:
    Renderer();
    void CreateSurface(Window& window, uint layerCount);

    // Paremeters for most of these will have a couple presets, stuff like
    // gbra8unorm or bgra16float
    // pnu or pncu 
    // vertex/uniform atributes follow an agreement defined in the docs
    
    // PNU and PNCU
    MTL::Buffer* CreateVertexBuffer();
    // Literally just a buffer of uints
    MTL::Buffer* CreateIndexBuffer();
    // RGBA, RGB, and HDR preset
    MTL::Texture* CreateTexture();

    // This one will likely have a static, dynamic, and slang preset. Will liekly need complex logic behind the scenes
    MTL::Library* CreateShader();
    // Dawg I have like one pipeline right now lol, maybe a seperate one for depth buffer or some shit
    MTL::RenderPipelineState* CreatePipeline();
    // Also only really need one right now but need to find out how to chain theim into other buffers
    MTL::RenderPassDescriptor& CreateRenderPass();

    // Thank god Metal has shared memory so I dont have to do any semaphore shit lolol
    // Uniform blocks predefined in shader layout but maybe i wanna add more or soemthin
    void UpdateUniformBlocks();

    // Query from drawable texture
    float GetFbWidth() const;
    float GetFbWidth() const; 

    ~Renderer();
private:

    CA::MetalLayer& layer;
    MetalInstance& instance;

    MTL::CommandBuffer* buffer;
    MTL::CommandEncoder* encoder;

    float fbWidth = 0;
    float fbHeight = 0;

};

#endif