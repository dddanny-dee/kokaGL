#ifndef INPUT_H
#define INPUT_H

#include "window/window.h"

#include "engine/scene/scene.h"

#include "nlohmann/json.hpp"
#include <filesystem>
#include <fstream>

class Input {
public:
    Input(Window& window, std::filesystem::path path);
    ~Input() = default;

    void UpdateWindow(Window& window);
    void UpdateCamera(const SDL_Event& window, Camera& camera, const float dt);

    Input(const Input&) = delete;
    Input& operator=(const Input&) = delete;
private:
    Window& window;
    SDL_Event* event;

    std::filesystem::path path;
    std::ifstream file;
    nlohmann::ordered_json source;

    float cursorX = 0;
    float cursorY = 0;
    double mouseSensitivity = 0;
    double touchpadSensitivity = 0;
    float movementSpeed = 0;
};

#endif