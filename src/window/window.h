#ifndef WINDOW_H
#define WINDOW_H

#include "SDL3/SDL.h"

class Window {
public:
    SDL_Window* Get();
    void PollEvents();  
    void SetVSync(bool state);
    void SetTitle(const char* title);
    void SetFullscreen(bool state);
    void SetRunning(bool state);

    const SDL_Event& Event() const;
    bool Running() const;
    bool Focused() const;
    int Width() const;
    int Height()  const;
    float CursorX() const;
    float CursorY() const;

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
protected:
    Window() = default;
    virtual ~Window();

    SDL_Window* window = NULL;
    SDL_Event event;
    int minWidth = 320;
    int minHeight = 240;
    int width = 0;
    int height = 0;
    float cursorX = 0;
    float cursorY = 0;   
    bool shouldRun = true;
    bool focused = true;
};

#if(__APPLE__)
    #include "SDL3/SDL_metal.h"
    class WindowMetal : public Window {
    public:
        WindowMetal(int width, int height, const char* title);
        void* Layer() const;
        ~WindowMetal();
    private:
        SDL_MetalView metalView;
    };
#else
    #include "glad/glad.h"
    class WindowOpenGL : public Window {
    public:
        WindowOpenGL(int widith, int height, const char* title);
        ~WindowOpenGL();
        const SDL_GLContext& Context();
    private:
        SDL_GLContext glContext = NULL;
    };
#endif

#endif