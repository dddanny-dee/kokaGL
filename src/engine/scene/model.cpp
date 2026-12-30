#include "model.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtc/quaternion.hpp"

Model::Model(const std::filesystem::path& path)
{
    ParseGLTF model(path);
    drawable = std::move(model.data);
    name = path.filename().string();
}

const std::string& Model::Name() const
{
    return name;
}

bool Model::Visible() const
{
    return visible;
}

void Model::SetVisible(bool visible)
{
    this->visible = visible;
}

void Model::DeleteRenderData()
{
    drawable.clear();
}

glm::mat4 Model::WorldModelMatrix() const
{
    auto translate = glm::translate(glm::mat4(1.f), position);
    auto rotate = glm::mat4_cast(orientation);
    auto size = glm::scale(glm::mat4(1.f), scale);
    return translate * rotate * size;
}

const std::vector<ProgressR::Drawable>& Model::RenderData()
{
    return drawable;
}