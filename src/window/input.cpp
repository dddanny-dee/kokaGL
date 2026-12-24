#include "input.h"

#include <print>

Input::Input(Window& window, std::filesystem::path path) : window(window)
{
	if (!std::filesystem::exists(path)) {
		// std::println("(UI) Input bindings not found: {}", path);
		throw std::runtime_error("");
	};
	file.open(path);
	source = nlohmann::ordered_json::parse(file);
	file.close();
	mouseSensitivity = source.at("mouse_sensitivity");
	touchpadSensitivity = source.at("touchpad_sensitivity");
}

void Input::UpdateWindow(Window &window)
{
	const bool* keys = SDL_GetKeyboardState(nullptr);

	if (keys[SDL_SCANCODE_ESCAPE]) {
		window.SetRunning(false);
	}
}

void Input::UpdateCamera(const SDL_Event& event, Camera &camera, const float dt)
{

	const bool* keys = SDL_GetKeyboardState(nullptr);

	SDL_GetMouseState(&cursorX, &cursorY);
	keys = SDL_GetKeyboardState(nullptr);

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

	double scrollX = 0;
    double scrollY = 0;

	if (event.type == SDL_EVENT_MOUSE_WHEEL) {
		scrollX = event.wheel.x;
		scrollY = event.wheel.y;
	}

    if (scrollX != 0.0) {
        float yaw = scrollX * touchpadSensitivity;
        float pitch = -scrollY * touchpadSensitivity;
        glm::quat qYaw = glm::angleAxis((float)yaw, glm::vec3(0.f,1.f,0.f));
        glm::quat qPitch = glm::angleAxis((float)pitch, glm::vec3(1.f,0.f,0.f));
        camera.SetOrientation(qYaw * camera.Orientation() * qPitch);
        return;
    }
}
