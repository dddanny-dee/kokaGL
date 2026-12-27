#ifndef MODEL_H
#define MODEL_H


#include "math/transform.h"
#include "formats/drawable.hpp"
#include "engine/parsers/gltf.h"

#include <filesystem>
#include <string>

class Model : public Transform {
public:
    Model(const std::filesystem::path& path);

    void DeleteRenderData();

    const std::string& Name() const;
    bool Visible() const;
    void SetVisible(bool visible);

    glm::mat4 WorldModelMatrix() const;
    const std::vector<ProgressR::Drawable>& RenderData();
private:
    std::string name;
    bool visible = true;
    glm::mat4 worldMatrix;
    std::vector<ProgressR::Drawable> drawable;
};

#endif