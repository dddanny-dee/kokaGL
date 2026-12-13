#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "engine/scene/scene.h"

#include <array>
#include <vector>
#include <memory>

struct ResourceIndex {
    unsigned int id;
    unsigned int vertexbufferindex;
    unsigned int indexbufferindex;
    std::array<unsigned int, 3> texturebufferindex;
};

class RenderInterface {
public:
    RenderInterface(Scene& scene);

    void Allocate(ProgressR::Primitive::PBR& primitive);

    void DrawFrustrumCull();

    ~RenderInterface(); 

private:
    std::vector<ResourceIndex> drawable;
};

#endif