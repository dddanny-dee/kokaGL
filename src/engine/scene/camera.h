#ifndef CAMERA_H
#define CAMERA_H

#include "math/transform.h"

#include <cstdint>
#include <glm/matrix.hpp>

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

	void Update(int32_t fbWidth, int32_t fbHeight);

	void SetNearPlane(float nearPlane);
	void SetFarPlane(float farPlane);
	void SetFOV(float eulerFOV);
	float NearPlane() const;
	float FarPlane() const;
	float FOV() const;

	const glm::mat4& View() const;
	const glm::mat4& InverseView() const;
    const glm::mat4& Projection(int32_t fbWidth, int32_t fbHeight) const;
	const glm::mat4& InverseProjection() const;

private:
	void UpdateProjection(int32_t fbWidth, int32_t fbHeight);
	void UpdateView();
	
	bool updateNextFrame = false;
	int32_t fbWidth = 0;
	int32_t fbHeight = 0;
	float eulerFOV = 70.f;
	float nearPlane = 0.1f;
	float farPlane = 100.f;
	glm::mat4 view = glm::mat4(1.f);
	glm::mat4 invView = glm::mat4(1.f);
	glm::mat4 projection = glm::mat4(1.f);
	glm::mat4 invProjection = glm::mat4(1.f);
};

#endif 