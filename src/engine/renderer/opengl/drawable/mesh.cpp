#include "mesh.h"

Mesh::Mesh(
    const std::vector<ProgressR::Vertex::PNU>& vertices,
    const std::vector<GLuint>& indices
) :
    vbo(std::move(vertices)), 
    ebo(std::move(indices))
{
    indicesCount = indices.size();
    vao.Bind();
    ebo.Bind();
    vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, position));
    vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, normal));
    vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, sizeof(ProgressR::Vertex::PNU), (void*)offsetof(ProgressR::Vertex::PNU, uv));
}

void Mesh::Draw(Shader &shader, const glm::mat4 &modelMatrix)
{
    vao.Bind();
    ebo.Bind();
    shader.Activate();

    shader.UploadUni("modelMatrix", modelMatrix);

    glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT,0);
}

Mesh::~Mesh()
{
}