#ifndef MODEL_H
#define MODEL_H

#include "math/transform.h"
#include "engine/parsers/gltf.h"

class Model : public Transform {
public:
    Model(const std::string& modelDir);
    std::vector<ProgressR::Primitive::PBR>* RenderData();

    void DeleteRenderData();
    
private:
    std::vector<ProgressR::Primitive::PBR> data;
};

#endif