#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "engine/renderer/opengl/buffers/vao.h"
#include "engine/renderer/opengl/buffers/vbo.h"
#include "engine/renderer/opengl/buffers/fbo.h"
#include "engine/renderer/opengl/resources/shader.h"

class Framebuffer {
    public:
        Framebuffer(const double& width, const double& height);
        void DrawToFramebuffer() const;
        void DrawToTarget(const Shader& shader, Framebuffer& target) const;
        void DrawToWindow(const Shader& shader) const;
        ~Framebuffer();
        GLuint frameBufferTextureID;
    private:
        double width;
        double height;
        VAO vao;
        VBO vbo;
        FBO fbo;
        // Implicitly created resources that aren't super relevant for the rest of the pipeline.
        GLuint RBO;
};

#endif