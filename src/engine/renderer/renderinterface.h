#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "engine/scene/scene.h"

struct ResIndx {
    string uuid
    int vertex
    int index
    int[] texture
    int pipeline
};

class RenderInterface {
public:
    RenderQueuePush(Model)
    RenderQueueDraw()
    RenderQueueClear()
protected:
    ResourceIndex LoadMeshResources()
    ResourceIndex PurgeMeshResources()

private:
    vec<VertexBuffer>
    vec<IndexBuffer>
    vec<TextureBuffer>
    vec<PipelineBuffer>
};

#endif