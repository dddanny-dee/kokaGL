#include "input.h"

Input::Input(Window &window) :
window(window),
event(window.Event())
{
	
}

void Input::Update(Camera &camera, const float dt)
{
	HandleKeyboardInput(camera, dt);
	HandleMouseInput(camera, dt);
}

void Input::HandleKeyboardInput(Camera &camera, const float dt)
{
	const bool* keys = SDL_GetKeyboardState(nullptr);

	if (keys[SDL_SCANCODE_ESCAPE]) {
		window.SetRunning(false);
	}

	if (keys[SDL_SCANCODE_E]) {
		camera.AddPosition(camera.LocalAxis({0.f, 0.f, -1.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_D]) {
		camera.AddPosition(camera.LocalAxis({0.f, 0.f, 1.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_S]) {
		camera.AddPosition(camera.LocalAxis({-1.f, 0.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_F]) {
		camera.AddPosition(camera.LocalAxis({1.f, 0.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_LSHIFT]) {
		camera.AddPosition(camera.LocalAxis({0.f, -1.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_SPACE]) {
		camera.AddPosition(camera.LocalAxis({0.f, 1.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[SDL_SCANCODE_G]) {
		camera.SetPosition({0.f, 0.f, 0.f});
	}

	if (keys[SDL_SCANCODE_H]) {
		camera.SetEulerRotation({0.f, 0.f, 0.f});
	}
}

void Input::HandleMouseInput(Camera &camera, const float dt)
{

    double scrollX = 0;
    double scrollY = 0;

	if (event.type == SDL_EVENT_MOUSE_WHEEL) {
		scrollX = event.wheel.x;
		scrollY = event.wheel.y;
	}

    if (scrollX != 0.0) {
        float yaw = scrollX * trackpadSensitivity;
        float pitch = -scrollY * trackpadSensitivity;
        glm::quat qYaw = glm::angleAxis((float)yaw, glm::vec3(0.f,1.f,0.f));
        glm::quat qPitch = glm::angleAxis((float)pitch, glm::vec3(1.f,0.f,0.f));
        camera.SetOrientation(qYaw * camera.Orientation() * qPitch);
        return;
    }
}
