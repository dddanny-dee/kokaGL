#ifndef INPUT_H
#define INPUT_H

#include "window/event.h"

#include "window/window.h"
#include "engine/scene/camera.h"

#include "nlohmann/json.hpp"

#include <queue>

class Input {
public:
    Input(std::filesystem::path path);

    Input(const Input&) = delete;
    Input& operator=(const Input&) = delete;
    Input(Input&&) = delete;
    Input& operator=(Input&&) = delete;
    ~Input() = default;
    
    void Update(const Event& event);
    void Reset();

    void ReloadBindings();
    void PropagateWindow(const Event& event, Window& window);
    void PropagateCameraMove(const Event& event, Camera& camera, const float dt);
    void PropagateCameraLook(const Event& event, Camera& camera);

private:
    std::filesystem::path path;

    struct WindowSDLKeyBindings {
        uint8_t close = 0;
        uint8_t fullscreenToggle = 0;
    };
    WindowSDLKeyBindings windowBindings;

    struct CameraSDLKeyBindings {
        uint8_t moveUp = 0;
        uint8_t moveDown = 0;
        uint8_t moveLeft = 0;
        uint8_t moveRight = 0;
        uint8_t moveForward = 0;
        uint8_t moveBackward = 0;
    };
    CameraSDLKeyBindings cameraBindings;

    float mouseSensitivity = 0;
    float touchpadSensitivity = 0;
    float movementSpeed = 0;

    float scrollX = 0;
    float scrollY = 0;
    float mouseX = 0;
    float mouseY = 0;
};

#endif