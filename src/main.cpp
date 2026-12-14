#include "errorchecks.h"

#include "window/window.h"
#include "window/input.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include "engine/renderer/ui.h"

#if (__APPLE__)
#include "engine/renderer/metal/metalrenderer.h"
using PlatformWindow = WindowMetal;
using PlatformRenderer = MetalRenderer;
using PlatformUI = DearUIMetal;
#else
#include "engine/renderer/opengl/openglrenderer.h"
using PlatformWindow = WindowOpenGL;
using PlatformRenderer = OpenGLRenderer;
using PlatformUI = DearUIOpenGL;
#endif

int main() {

    SDL_Init(SDL_INIT_VIDEO);

    ErrorCheck::RequireMacDir();
    ErrorCheck::RequireAssetDir();

    PlatformWindow window(800, 600, "kokaGL");

    Scene scene("data/scene.json", false);
    scene.SetPrimaryCamera(0);

    Framepacer framepacer;
    PlatformRenderer renderer(window, "data/metal.json");
    Input input(window);
    
    auto modelResource = renderer.AllocateModel(*scene.ModelList()[0].get());
	while (window.Running())
	{
        framepacer.Start();

		window.PollEvents();

		input.UpdateCamera(*scene.CameraList().at(0), framepacer.DeltaTime());
    
        renderer.DrawModel(
            modelResource,
            scene.PrimaryCamera().ViewMatrix(),
            scene.PrimaryCamera().ProjectionMatrix(renderer.FbWidth(), renderer.FbHeight()),
            scene.ModelList()[0].get()->WorldModelMatrix()
        );

		framepacer.End();
	}

    SDL_Quit();

    return 0;
}
