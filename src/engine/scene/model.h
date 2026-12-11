#ifndef MODEL_H
#define MODEL_H

#include "math/transform.h"
#include "engine/parsers/gltf.h"
#include "math/matrixops.hpp"

class Model : public Transform {
public:
    Model(const std::string& modelDir);
    std::vector<ProgressR::Primitive::PBR>* RenderData();
    glm::mat4 LocalModelMatrix();
    glm::mat4 WorldModelMatrix();
    void DeleteRenderData();
private:
    std::vector<ProgressR::Primitive::PBR> primitive;
};

#endif