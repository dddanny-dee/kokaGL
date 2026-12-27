#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H

#include "engine/renderer/metal/metalrenderer.h"

class RenderInterface {
public:
    RenderInterface(Scene& scene);

    void Allocate();

    void DrawFrustrumCull();

    ~RenderInterface(); 

private:

};

#endif