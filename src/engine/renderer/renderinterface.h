#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "engine/scene/scene.h"

#include <array>
#include <vector>
#include <memory>

struct ResourceIndex {
    std::pair<unsigned int, unsigned int> id;
    std::pair<unsigned int, unsigned int> vertexbufferindex;
    std::pair<unsigned int, unsigned int> indexbufferindex;
    std::array<std::pair<unsigned int, unsigned int>, 3> texturebufferindex;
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