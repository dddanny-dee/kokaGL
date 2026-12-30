#include "event.h"

#include <filesystem>
#include "SDL3/SDL_filesystem.h"

void Event::SetProgramPath()
{
    std::filesystem::current_path(SDL_GetBasePath());
}

bool Event::Poll()
{
    auto result = SDL_PollEvent(&event);
    UpdateKeys();
    UpdateScrollMotion();
    UpdateMouseMotion();
    UpdateMouseButton();
    return result;
}

void Event::CloseRequested(bool& running) const
{
    if (event.type == SDL_EVENT_QUIT) {
        running = false;
    } else {
        running = true;
    }
}

void Event::FocusRequested(bool& focused) const
{
    if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
        focused = true;
    } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        focused = false;
    }
}

const bool *Event::Keys() const
{
    return keys;
}

std::pair<float, float> Event::ScrollMotion() const
{
    return std::pair<float, float>(scrollX, scrollY);
}

std::pair<float, float> Event::MouseMotion() const
{
    return std::pair<float, float>(mouseMotionX, mouseMotionY);
}

std::pair<bool, bool> Event::MouseState() const
{
    return std::pair<bool, bool>(mouseLeft, mouseRight);
}

void Event::UpdateKeys()
{
    keys = SDL_GetKeyboardState(nullptr);
}

void Event::UpdateScrollMotion()
{
    if (event.type == SDL_EVENT_MOUSE_WHEEL) {
        scrollX = event.wheel.x;
        scrollY = event.wheel.y;
    } else {
        scrollX = 0;
        scrollY = 0;
    }
}

void Event::UpdateMouseMotion()
{
    if (event.type == SDL_EVENT_MOUSE_MOTION) {
        mouseMotionX = event.motion.xrel;
        mouseMotionY = event.motion.yrel;
    } else {
        mouseMotionX = 0;
        mouseMotionY = 0;
    }
}

void Event::UpdateMouseButton()
{
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mouseLeft = true;
        } else {
            mouseLeft = false;
        }
        if (event.button.down == SDL_BUTTON_RIGHT) {
            mouseRight = true;
        } else {
            mouseRight = false;
        }
    }
}