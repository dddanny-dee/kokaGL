#include "input.h"

#include <fstream>
#include <print>

Input::Input(std::filesystem::path path)
{
	this->path = path;
	ReloadBindings();
}

void Input::Update(const Event& event)
{
	event.Keys();

	scrollX += event.ScrollMotion().first;
	scrollY += event.ScrollMotion().second;
	mouseX += event.MouseMotion().first;
	mouseY += event.MouseMotion().second;
}

void Input::Reset()
{
	scrollX = 0;
	scrollY = 0;
	mouseX = 0;
	mouseY = 0;
}

void Input::ReloadBindings()
{
	if (!std::filesystem::exists(path)) {
		std::println("(UI) Input bindings not found: {}", std::string(path));
	};
	
	std::ifstream file;
	file.open(path);
	nlohmann::ordered_json source;
	source = nlohmann::ordered_json::parse(file);
	file.close();

	mouseSensitivity = source.at("mouse_sensitivity");
	touchpadSensitivity = source.at("touchpad_sensitivity");
	movementSpeed = source.at("movement_speed");

	auto key = [](const nlohmann::ordered_json& section, const char* action) {
		auto name = section.at(action).at("key").get<std::string>();
		SDL_Scancode code = SDL_GetScancodeFromName(name.c_str());
		if (code == SDL_SCANCODE_UNKNOWN) std::println("(Input) Unknown key '{}' for {}", name, action);
		return code;
	};

	auto& window = source.at("window");
	windowBindings.close = key(window, "close");
	windowBindings.fullscreenToggle = key(window, "fullscreen_toggle");

	auto& camera = source.at("camera");
	cameraBindings.moveUp = key(camera, "move_up");
	cameraBindings.moveDown = key(camera, "move_down");
	cameraBindings.moveLeft = key(camera, "move_left");
	cameraBindings.moveRight = key(camera, "move_right");
	cameraBindings.moveForward = key(camera, "move_forward");
	cameraBindings.moveBackward = key(camera, "move_backward");
}

void Input::PropagateWindow(const Event& event, Window& window)
{
	auto keys = event.Keys();

	if (keys[windowBindings.close]) {
		window.Close();
	}

	if (keys[windowBindings.fullscreenToggle]) {
		window.ToggleFullscreen();
	}
}

void Input::PropagateCameraMove(const Event& event, Camera &camera, const float dt)
{
	auto keys = event.Keys();

	if (keys[cameraBindings.moveUp]) {
		camera.AddPosition(camera.LocalAxis({0.f, 1.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[cameraBindings.moveDown]) {
		camera.AddPosition(camera.LocalAxis({0.f, -1.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[cameraBindings.moveLeft]) {
		camera.AddPosition(camera.LocalAxis({-1.f, 0.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[cameraBindings.moveRight]) {
		camera.AddPosition(camera.LocalAxis({1.f, 0.f, 0.f}) * dt * movementSpeed);
	}

	if (keys[cameraBindings.moveForward]) {
		camera.AddPosition(camera.LocalAxis({0.f, 0.f, -1.f}) * dt * movementSpeed);
	}

	if (keys[cameraBindings.moveBackward]) {
		camera.AddPosition(camera.LocalAxis({0.f, 0.f, 1.f}) * dt * movementSpeed);
	}
}

void Input::PropagateCameraLook(const Event& event, Camera &camera)
{
	// Touchpad
	if ((scrollX != 0) || (scrollY != 0)) {
		float yaw = scrollX * touchpadSensitivity;
		float pitch = -scrollY * touchpadSensitivity;
		glm::quat qYaw = glm::angleAxis((float)yaw, glm::vec3(0.f,1.f,0.f));
		glm::quat qPitch = glm::angleAxis((float)pitch, glm::vec3(1.f,0.f,0.f));
		camera.SetOrientation(qYaw * camera.Orientation() * qPitch);
	}
	/*
	// Mouse
	if (((mouseX != 0) || (mouseY != 0) && mouseRight)) {
		float yaw = mouseX * mouseSensitivity;
		float pitch = mouseY * mouseSensitivity;
		glm::quat qYaw = glm::angleAxis((float)yaw, glm::vec3(0.f,1.f,0.f));
		glm::quat qPitch = glm::angleAxis((float)pitch, glm::vec3(1.f,0.f,0.f));
		camera.SetOrientation(qYaw * camera.Orientation() * qPitch);
	}
	*/
}
