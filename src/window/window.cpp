#include "window.h"

#include <filesystem>

void Window::Update(const Event& event)
{
    if (event.CloseRequested()) Close();
    event.FocusRequested(focused);

    SDL_GetWindowSize(window, &width, &height);
    SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
    scale = SDL_GetWindowDisplayScale(window);

    SDL_GetMouseState(&cursorX, &cursorY);
}

bool Window::ShouldRun() const
{
    return running;
}

void Window::Close()
{
    running = false;
}

void Window::SetVSync(bool state)
{
    SDL_SetWindowSurfaceVSync(window, state);
}

void Window::SetTitle(const char* title)
{
    SDL_SetWindowTitle(window, title);
}

void Window::SetFullscreen(bool state)
{
    SDL_SetWindowFullscreen(window, state); 
}

void Window::ToggleFullscreen()
{
    this->fullscreen = !this->fullscreen;
    SetFullscreen(this->fullscreen);
}

bool Window::Focused() const
{
    return focused;
}

int32_t Window::Width() const
{
    return width;
}

int32_t Window::Height() const
{
    return height;
}

int32_t Window::PixelWidth() const
{
    return pixelWidth;
}

int32_t Window::PixelHeight() const
{
    return pixelHeight;
}

float Window::Scale() const
{
    return scale;
}

float Window::CursorX() const
{
    return cursorX;
}

float Window::CursorY() const
{
    return cursorY;
}

float Window::CursorXNorm() const
{
    return static_cast<float>(cursorX) * scale / static_cast<float>(pixelWidth);
}

float Window::CursorYNorm() const
{
    return static_cast<float>(cursorY) * scale / static_cast<float>(pixelHeight);
}

Window::~Window()
{
    SDL_DestroyWindow(window);
}

#if(__APPLE__)
    WindowMetal::WindowMetal(int width, int height, const char *title)
    {
        window = SDL_CreateWindow(
            title, 
            width, 
            height, 
            SDL_WINDOW_METAL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
        );
        if (!window) throw std::runtime_error("Failed to create a window and renderer");

        metalView = SDL_Metal_CreateView(window);

        SDL_SetWindowMinimumSize(window, minWidth, minHeight);

        SDL_GetWindowSize(window, &width, &height);
        SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
        scale = SDL_GetWindowDisplayScale(window);
    }

    void *WindowMetal::Layer() const
    {
        return SDL_Metal_GetLayer(metalView);
    }

    WindowMetal::~WindowMetal()
    {
        SDL_Metal_DestroyView(metalView);
    }
#else
    WindowOpenGL::WindowOpenGL(int width, int height, const char* title)
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        
        window = SDL_CreateWindow(
            title, 
            width, 
            height, 
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
        );
        if (!window) throw std::runtime_error("Failed to create a window and renderer");

        glContext = SDL_GL_CreateContext(window);
        if (!glContext) throw std::runtime_error("Failed to create an OpenGL context");
        SDL_GL_MakeCurrent(window, glContext);

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) std::runtime_error("Failed to initialize GLAD");

        SDL_GL_SwapWindow(window);
    }

    WindowOpenGL::~WindowOpenGL()
    {
        SDL_GL_DestroyContext(glContext);
    }
    
    const SDL_GLContext& WindowOpenGL::Context()
    {
        return glContext;
    }
#endif