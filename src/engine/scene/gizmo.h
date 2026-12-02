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
    using Transform::GetPosition;

    using Transform::SetScale;
    using Transform::GetScale;

    Gizmo(const std::string& imgDir);
    const TextureFormat::TextureData* GetTexData() const;
private:
    TextureFormat::TextureData textureData;
};
#endif