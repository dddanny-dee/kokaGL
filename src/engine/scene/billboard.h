#ifndef GIZMO_H
#define GIZMO_H

#include "formats/texture.hpp"
#include "math/transform.h"
#include "engine/parsers/png.h"

#include <vector>

class Billboard : private Transform {
public:
    using Transform::SetPosition;
    using Transform::AddPosition;
    using Transform::Position;

    using Transform::SetScale;
    using Transform::Scale;

    Billboard(const std::string& imgDir);
    const ProgressR::Texture::Image* TexData() const;
private:
    ProgressR::Texture::Image image;
};
#endif