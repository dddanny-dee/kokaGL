#ifndef INPUT_H
#define INPUT_H

#include "window/window.h"

#include "engine/scene/scene.h"

class Input {
public:
    Input(Window& window);
    void UpdateCamera(Camera& camera, const float dt);
private:

    Window* window;
    SDL_Event* event;

    const bool* keys = nullptr;

    float movementSpeed = 10.f;
    double mouseSensitivity = 0.001f;
    double trackpadSensitivity = 0.025f;

    size_t maxHistory = 2;
    bool firstClick = true;
};

#endif