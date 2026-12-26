#ifndef EVENT_H
#define EVENT_H

#include "SDL3/SDL_events.h"

#include <utility>

class Event {
public:
    // There must be exactly one event class for the lifetime of the program. 
    Event() = default;
    
    // False until event queue is drained.
    bool Poll();

    const bool* Keys() const;
    std::pair<float, float> MouseWheelDelta() const;
    bool CloseRequested() const;
    void FocusRequested(bool& focused) const;
    std::pair<float, float> CursorPos() const;

    Event(const Event&) = delete;
    Event& operator=(const Event&) = delete;
    Event(Event&&) = delete;
    Event& operator=(Event&&) = delete;
    ~Event() = default;
private:
    friend class DearUI;
    SDL_Event event;
        
    const bool* keys;
    float scrollDeltaX = 0;
    float scrollDeltaY = 0;

    bool closeRequested = false;
    bool fullscreenRequested = false;
    bool focused = false;
    float mousePosX = 0;
    float mousePosY = 0;

    void SetProgramPath();

    void UpdateKeys();
    void UpdateMousePos();
    void UpdateScrollWheelDelta();
};

#endif