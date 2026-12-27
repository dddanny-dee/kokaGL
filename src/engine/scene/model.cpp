#include "model.h"

Model::Model(const std::filesystem::path& path)
{
    ParseGLTF model(path);
    drawable = std::move(model.data);
}

void Model::DeleteRenderData()
{
    drawable.clear();
}

glm::mat4 Model::WorldModelMatrix() const
{
    return MatrixOps::TRSMatrix(
        position,
        orientation,
        scale
    );
}

const std::vector<ProgressR::Drawable>& Model::RenderData()
{
    return drawable;
}