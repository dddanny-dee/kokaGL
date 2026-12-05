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

    Lamp();
    Lamp(glm::vec4 color);
    // Kind of pointless when shaders exist, but whatever.
    void SetColor(glm::vec4 color);
    glm::vec4 Color();
    void SetType(int type);
    int Type();

private:
    int type = 0;
    glm::vec4 color = {1.f, 1.f, 1.f,  1.f};
};

#endif