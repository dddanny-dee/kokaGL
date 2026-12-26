#ifndef INPUT_H
#define INPUT_H

#include "window/event.h"

#include "window/window.h"
#include "engine/scene/camera.h"

#include "nlohmann/json.hpp"

class Input {
public:
    Input(std::filesystem::path path);
    ~Input() = default;

    void Update(const Event& event);

    void ReloadBindings();
    void PropagateWindow(const Event& event, Window& window);
    void PropagateCameraMove(const Event& event, Camera& camera, const float dt);
    void PropagateCameraLook(const Event& event, Camera& camera);

    Input(const Input&) = delete;
    Input& operator=(const Input&) = delete;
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
};

#endif