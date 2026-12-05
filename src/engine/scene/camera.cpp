#include "camera.h"

void Camera::SetNearPlane(float nearPlane)
{
    this->nearPlane = nearPlane;
}

void Camera::SetFarPlane(float farPlane)
{
    this->farPlane = farPlane;
}

void Camera::SetFOV(float eulerFOV)
{
    this->eulerFOV = eulerFOV;
}

glm::mat4 Camera::ViewMatrix() const
{
    return MatrixOps::ViewMatrix(position, orientation);
}

glm::mat4 Camera::ProjectionMatrix(unsigned int fbWidth, unsigned int fbHeight) const
{
    return MatrixOps::PerspectiveMatrix(eulerFOV, fbWidth, fbHeight, nearPlane, farPlane);
}
