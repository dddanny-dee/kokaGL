#ifndef LAMP_H
#define LAMP_H

#include "math/transform.h"

class Lamp : private Transform {
public:
    using Transform::SetPosition;
    using Transform::AddPosition;
    using Transform::Position;

    using Transform::SetOrientation;
    using Transform::Orientation;
    using Transform::SetEulerRotation;
    using Transform::EulerRotation;
    using Transform::AddEulerRotation;
    using Transform::LocalAxis;
    using Transform::ForwardAxis;

    Lamp() = default;
    Lamp(const glm::vec4& color);

    void SetColor(const glm::vec4& color);
    const glm::vec4& Color();

    ~Lamp() = default;
private:
    glm::vec4 color = {1.f, 1.f, 1.f, 1.f};
};

#endif