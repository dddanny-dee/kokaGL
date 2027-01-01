#include <filesystem>

#if (__APPLE__)
    #include "metal-backend/src/metalrenderer.h"
    #include "src/renderer/ui.h"
    using PlatformWindow = WindowMetal;
    using PlatformRenderer = MetalRenderer;
    using PlatformUI = DearUIMetal;
#else
    #include "engine/renderer/opengl/openglrenderer.h"
    using PlatformWindow = WindowOpenGL;
    using PlatformRenderer = OpenGLRenderer;
    using PlatformUI = DearUIOpenGL;
#endif