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

glm::mat4 Camera::CameraMatrix(int fbWidth, int fbHeight) const
{
    return MatrixOps::PerspectiveView(
        eulerFOV,
        fbWidth,
        fbHeight,
        nearPlane,
        farPlane,
        position,
        orientation
    );
}

glm::mat4 Camera::RotationMatrix() const
{
    return MatrixOps::RotationInverseMatrix(orientation);
}