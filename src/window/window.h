#ifndef WINDOW_H
#define WINDOW_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_metal.h>

#include "engine/parsers/png.h"

#include <iostream>
#include <stdexcept>

enum class GfxAPI {
    OpenGL460,
    Metal4
};

class Window {
public:
    Window(unsigned int width, unsigned int height, const char* title, GfxAPI backend);
    SDL_Window* GetPtr() const;

    void PollEvents();

    void VerticalSync(bool state) const;
    void RenameWindow(const char* title) const;
    void EnableFullscreen() const;
    void DisableFullscreen() const;
    
    bool ShouldClose() const;

    int GetWidth() const;
    int GetHeight()  const;
    int GetCursorPosX() const;
    int GetCursorPosY() const;
    
    int GetFbWidth() const;
    int GetFbHeight() const;

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    ~Window();

private:
    const int minWidth = 320;
    const int minHeight = 240;
    SDL_Window* window = nullptr;

    SDL_Event event;

    int width;
    int height;
    float cursorPosX = 0;
    float cursorPosY = 0;
};

#endif      