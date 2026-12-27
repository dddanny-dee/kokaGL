#ifndef MODEL_H
#define MODEL_H


#include "math/transform.h"
#include "math/matrixops.hpp"
#include "formats/drawable.hpp"
#include "engine/parsers/gltf.h"

#include <filesystem>

class Model : public Transform {
public:
    Model(const std::filesystem::path& path);

    void DeleteRenderData();

    glm::mat4 WorldModelMatrix() const;
    const std::vector<ProgressR::Drawable>& RenderData();
private:
    bool visible = true;
    glm::mat4 worldMatrix;
    std::vector<ProgressR::Drawable> drawable;
};

#endif