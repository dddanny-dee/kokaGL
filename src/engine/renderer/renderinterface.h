#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "engine/scene/scene.h"

#include <array>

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