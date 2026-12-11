#ifndef MESH_H
#define MESH_H

#include "glm/gtc/quaternion.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "engine/renderer/opengl/buffers/vao.h"
#include "engine/renderer/opengl/buffers/ebo.h"
#include "engine/renderer/opengl/resources/shader.h"
#include "engine/renderer/opengl/resources/texture.h"

#include "formats/vertex.hpp"

#include <memory>

class Mesh {
public:
    Mesh(
        const std::vector<ProgressR::Vertex::PNU>& vertices,
        const std::vector<unsigned int>& indices
    );
    void Draw(
        Shader& shader,
        const glm::mat4 &modelMatrix
    );
    ~Mesh();
private:
    VAO vao; 
    VBO vbo;
    EBO ebo;
    unsigned int indicesCount = 0;
};

#endif