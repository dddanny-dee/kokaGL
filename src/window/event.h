#ifndef EVENT_H
#define EVENT_H

#include "SDL3/SDL_events.h"

#include <utility>

class Event {
public:
    // There must be exactly one event class for the lifetime of the program. 
    Event() = default;
    
    Event(const Event&) = delete;
    Event& operator=(const Event&) = delete;
    Event(Event&&) = delete;
    Event& operator=(Event&&) = delete;
    ~Event() = default;

    void SetProgramPath();
    bool Poll();

    void CloseRequested(bool& running) const;
    void FocusRequested(bool& focused) const;

    const bool* Keys() const;

    std::pair<float, float> ScrollMotion() const;
    std::pair<float, float> MouseMotion() const;
    std::pair<bool, bool> MouseState() const;
private:
    friend class DearUI;
    SDL_Event event;

    void UpdateKeys();
    const bool* keys;

    void UpdateScrollMotion();
    float scrollX = 0;
    float scrollY = 0;

    void UpdateMouseMotion();
    float mouseMotionX = 0;
    float mouseMotionY = 0;

    void UpdateMouseButton();
    bool mouseLeft = false;
    bool mouseRight = false;
};

#endif