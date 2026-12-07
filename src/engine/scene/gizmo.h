#ifndef GIZMO_H
#define GIZMO_H

#include "formats/texture.hpp"
#include "math/transform.h"
#include "engine/parsers/png.h"

#include <vector>

class Gizmo : private Transform {
public:
    using Transform::SetPosition;
    using Transform::AddPosition;
    using Transform::Position;

    using Transform::SetScale;
    using Transform::Scale;

    Gizmo(const std::string& imgDir);
    const ProgressR::Texture::PBRImage* TexData() const;
private:
    ProgressR::Texture::PBRImage textureData;
};
#endif