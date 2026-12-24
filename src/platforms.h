#include <filesystem>

#if (__APPLE__)
    #include "engine/renderer/metal/metalrenderer.h"
    #include "engine/renderer/ui.h"
    using PlatformWindow = WindowMetal;
    using PlatformRenderer = MetalRenderer;
    using PlatformUI = DearUIMetal;
#else
    #include "engine/renderer/opengl/openglrenderer.h"
    using PlatformWindow = WindowOpenGL;
    using PlatformRenderer = OpenGLRenderer;
    using PlatformUI = DearUIOpenGL;
#endif