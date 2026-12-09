#include "model.h"

Model::Model(const std::string& modelDir)
{
    ParseGLTF model(modelDir);
    data = std::move(model.data);
}
std::vector<ProgressR::Primitive::PBR>* Model::RenderData()
{
    return &data;
}

void Model::DeleteRenderData()
{
    data.clear();
}