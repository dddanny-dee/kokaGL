#include "model.h"

Model::Model(const std::string& modelDir)
{
    ParseGLTF model(modelDir);
    primitive = std::move(model.data);
}
std::vector<ProgressR::Primitive::PBR>* Model::RenderData()
{
    return &primitive;
}

glm::mat4 Model::LocalModelMatrix()
{
    return glm::mat4(1.f);
}

glm::mat4 Model::WorldModelMatrix()
{
    return MatrixOps::TRSMatrix(
        position,
        orientation,
        scale
    );
}

void Model::DeleteRenderData()
{
    primitive.clear();
}