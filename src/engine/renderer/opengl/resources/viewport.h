#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "glad/glad.h"
#include "glm/glm.hpp"

#include "engine/renderer/opengl/buffers/ubo.h"
#include "engine/renderer/opengl/resources/shader.h"

class Viewport
{
public:
	Viewport();
    void Resize(int width, int height);
    ~Viewport();
private:
    int prevWidth = 0;
    int prevHeight = 0;
};

#endif