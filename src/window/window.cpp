#include "window.h"

Window::Window(unsigned int width, unsigned int height, const char *title, GfxAPI backend) : 
width(width),
height(height)
{
    SDL_Init(SDL_INIT_VIDEO);

    if (backend == GfxAPI::Metal4) {
        window = SDL_CreateWindow(title, width, height, SDL_WINDOW_METAL | SDL_WINDOW_RESIZABLE);

        if (!window) throw std::runtime_error("Failed to create a window");

        metalView = SDL_Metal_CreateView(window);
    }

    SDL_SetWindowMinimumSize(window, minWidth, minHeight);

}

void Window::PollEvents()
{
    SDL_PollEvent(&event);

    SDL_GetWindowSize(window, &width, &height);
    SDL_GetMouseState(&cursorPosX, &cursorPosY);
}

void Window::RenameWindow(const char* title) const
{
    SDL_SetWindowTitle(window, title);
}

void Window::EnableFullscreen() const
{
    SDL_SetWindowFullscreen(window, true);
}

void Window::DisableFullscreen() const
{
    SDL_SetWindowFullscreen(window, false); 
}

void Window::VerticalSync(bool state) const
{
    // TODO: May or may not work as intended
    SDL_SetWindowSurfaceVSync(window, state);
}

SDL_Window *Window::GetPtr() const
{
    return window;
}

void *Window::GetMetalLayer()
{
    return SDL_Metal_GetLayer(metalView);
}

bool Window::ShouldClose() const
{
    if (event.type == SDL_EVENT_QUIT) {
        return true;
    } else {
        return false;
    }
}

int Window::GetWidth() const
{
    return width;
}

int Window::GetHeight() const
{
    return height;
}

int Window::GetCursorPosX() const
{
    return cursorPosX;
}

int Window::GetCursorPosY() const
{
    return cursorPosY;
}

Window::~Window()
{
    SDL_DestroyWindow(window);
}