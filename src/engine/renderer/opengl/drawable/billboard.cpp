#include "billboard.h"

Billboard::Billboard () :
    vbo(ProgressR::DefaultAssets::quadVertex),
    ebo(ProgressR::DefaultAssets::quadIndex)
{
    vao.Bind();
    ebo.Bind();
    vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, position));
    vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, normal));
    vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, uv));
}

void Billboard::Draw(
    Shader &shader,
    const glm::vec3 &position,
    const glm::vec2 &scale)
{
    vao.Bind();
    ebo.Bind();
    shader.Activate();

    glm::mat4 translationMatrix = glm::mat4(1.0f);
    translationMatrix = glm::translate(translationMatrix, position);
    glm::mat4  scalingMatrix = glm::mat4(1.0f);
    scalingMatrix = glm::scale(scalingMatrix, {scale, 1.f});
    glm::mat4 modelMatrix = translationMatrix * scalingMatrix;

    shader.UploadUni("modelMatrix", modelMatrix);

    glDrawElements(GL_TRIANGLES, ProgressR::DefaultAssets::quadIndex.size(), GL_UNSIGNED_INT,0);
}

Billboard::~Billboard()
{
    // Intentionally left blank.
}
