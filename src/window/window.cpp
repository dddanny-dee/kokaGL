#include "window.h"

#include <filesystem>

void Window::PollEvents()
{
    SDL_PollEvent(&event);
    SDL_GetWindowSize(window, &width, &height);
    SDL_GetMouseState(&cursorPosX, &cursorPosY);

    if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
        focused = true;
    } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        focused = false;
    }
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
    SDL_SetWindowFullscreen(window, false); 
}

void Window::SetRunning(bool state)
{
    shouldRun = state;
}

SDL_Window *Window::Get() const
{
    return window;
}

SDL_Event& Window::Event()
{
    return event;
}

bool Window::Running() const
{
    return shouldRun;
}

bool Window::Focused() const
{
    return focused;
}

int Window::Width() const
{
    return width;
}

int Window::Height() const
{
    return height;
}

int Window::CursorPosX() const
{
    return cursorPosX;
}

int Window::CursorPosY() const
{
    return cursorPosY;
}

Window::~Window()
{
    SDL_DestroyWindow(window);
    SDL_Quit();
}

#if(__APPLE__)
    WindowMetal::WindowMetal(int width, int height, const char *title)
    {
        // XNU Runs programs from the root for whatever reason.
        std::filesystem::current_path(SDL_GetBasePath());

        window = SDL_CreateWindow(
            title, 
            width, 
            height, 
            SDL_WINDOW_METAL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
        );
        if (!window) throw std::runtime_error("Failed to create a window and renderer");

        metalView = SDL_Metal_CreateView(window);

        SDL_SetWindowMinimumSize(window, minWidth, minHeight);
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