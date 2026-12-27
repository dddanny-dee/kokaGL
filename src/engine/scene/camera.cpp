#include "camera.h"

#include <cassert>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtc/quaternion.hpp"

void Camera::Update(int32_t fbWidth, int32_t fbHeight)
{

    UpdateProjection(fbWidth, fbHeight);
    UpdateView();
}

void Camera::SetNearPlane(float nearPlane)
{
    this->nearPlane = nearPlane;
    updateNextFrame = true;
}

void Camera::SetFarPlane(float farPlane)
{
    this->farPlane = farPlane;
    updateNextFrame = true;
}

void Camera::SetFOV(float eulerFOV)
{
    this->eulerFOV = eulerFOV;
    updateNextFrame = true;
}

float Camera::NearPlane() const
{
    return nearPlane;
}

float Camera::FarPlane() const
{
    return farPlane;
}

float Camera::FOV() const
{
    return eulerFOV;
}

const glm::mat4 &Camera::View() const
{
    return view;
}

const glm::mat4 &Camera::InverseView() const
{
    return invView;
}

const glm::mat4 &Camera::Projection(int32_t fbWidth, int32_t fbHeight) const
{
    return projection;
}

const glm::mat4 &Camera::InverseProjection() const
{
    return invProjection;
}

void Camera::UpdateProjection(int32_t fbWidth, int32_t fbHeight)
{
    assert(fbWidth && fbHeight && "Tried to pass 0 to camera matrix");
    if ((this->fbWidth != fbWidth) || (this->fbHeight != fbHeight) || updateNextFrame) {
        this->fbWidth = fbWidth;
        this->fbHeight = fbHeight;

        projection = glm::perspective(
            glm::radians(eulerFOV),
            static_cast<float>(fbWidth) / static_cast<float>(fbHeight),
            nearPlane,
            farPlane
        );
        invProjection = glm::inverse(projection);
        updateNextFrame = false;
    }
}

void Camera::UpdateView()
{
    auto invRot = glm::mat4_cast(glm::conjugate(orientation));
    view = glm::translate(invRot, -position);
    invView = glm::inverse(view);
}