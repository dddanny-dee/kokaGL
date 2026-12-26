#include "event.h"

#include <filesystem>
#include "SDL3/SDL_filesystem.h"

bool Event::Poll()
{
    UpdateKeys();
    UpdateMousePos();
    UpdateScrollWheelDelta();

    return SDL_PollEvent(&event);
}

const bool *Event::Keys() const
{
    return this->keys;
}

std::pair<float, float> Event::MouseWheelDelta() const
{
    return std::pair<float, float>(scrollDeltaX, scrollDeltaY);
}

bool Event::CloseRequested() const
{
    if (event.type == SDL_EVENT_QUIT) {
        return true;
    } else {
        return false;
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

std::pair<float, float> Event::CursorPos() const
{
    return std::pair<float, float>(mousePosX, mousePosY);
}

void Event::SetProgramPath()
{
    std::filesystem::current_path(SDL_GetBasePath());
}

void Event::UpdateKeys()
{
    keys = SDL_GetKeyboardState(nullptr);
}

void Event::UpdateMousePos()
{
    SDL_GetMouseState(&mousePosX, &mousePosY);
}

void Event::UpdateScrollWheelDelta()
{
    scrollDeltaX = 0.f;
    scrollDeltaY = 0.f;

    if (event.type == SDL_EVENT_MOUSE_WHEEL) {
        this->scrollDeltaX = event.wheel.x;
        this->scrollDeltaY = event.wheel.y;
    }
}