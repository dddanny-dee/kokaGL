#ifndef CAMERA_H
#define CAMERA_H

#include "math/matrixops.hpp"
#include "math/transform.h"

class Camera : public Transform
{
public:
    using Transform::SetPosition;
	using Transform::AddPosition;
	using Transform::Position;

	using Transform::SetOrientation;
	using Transform::Orientation;
	using Transform::SetEulerRotation;
	using Transform::AddEulerRotation;
	using Transform::EulerRotation;
	using Transform::LocalAxis;
	using Transform::ForwardAxis;

	void SetNearPlane(float nearPlane);
	void SetFarPlane(float farPlane);
	void SetFOV(float eulerFOV);
    glm::mat4 CameraMatrix(int fbWidth, int fbHeight) const;
    glm::mat4 RotationMatrix() const;

private:
	float eulerFOV = 70.f;
	float fbWidth = 0.f;
	float fbHeight = 0.f;
	float nearPlane = 0.1f;
	float farPlane = 100.f;
};

#endif 