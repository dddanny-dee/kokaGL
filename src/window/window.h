#ifndef WINDOW_H
#define WINDOW_H

#include "SDL3/SDL_video.h"

#include "window/event.h"

class DearUI;

class Window {
public:
    void Update(const Event& event);

    void Close();
    void SetVSync(bool state);
    void SetTitle(const char* title);
    void SetFullscreen(bool state);
    void ToggleFullscreen();
    
    bool ShouldRun() const;
    bool Focused() const;
    int Width() const;
    int Height()  const;
    float PixelWidth() const;
    float PixelHeight() const;
    float CursorX() const;
    float CursorY() const;
protected:
    Window() = default;
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete; 
    virtual ~Window();
    
    friend class DearUI;
    SDL_Window* window = NULL;

    int minWidth = 320;
    int minHeight = 240;

    bool running = true;
    bool focused = true;
    bool fullscreen = false;

    int width = 0;
    int height = 0;
    float scale = 0;
    float cursorX = 0;
    float cursorY = 0;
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