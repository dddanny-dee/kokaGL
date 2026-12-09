#include "errorchecks.h"

#include "window/window.h"
#include "window/input.h"
// #include "window/ui.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include "engine/renderer/metal/renderer.h"

#if (__APPLE__)
    using PlatformWindow = WindowMetal;
    #else
    using PlatformWindow = WindowOGL;
#endif

int main() {

    SDL_Init(SDL_INIT_VIDEO);

    ErrorCheck::RequireMacDir();
    ErrorCheck::RequireAssetDir();

    PlatformWindow window(800, 600, "kokaGL");
    RendererMetal renderer(window, 2);

	Input input(window);
    Framepacer framepacer;
	Scene scene("data/scene.json", false);
    scene.SetPrimaryCamera(0);

    renderer.Init(*scene.ModelList()[0].get());
	
	while (window.Running())
	{
        framepacer.Start();

		window.PollEvents();

		input.Update(scene.PrimaryCamera(), framepacer.DeltaTime());

        renderer.Draw(
            scene.PrimaryCamera().ViewMatrix(),
            scene.PrimaryCamera().ProjectionMatrix(renderer.FbWidth(), renderer.FbHeight())
        );

		framepacer.End();
	}

    SDL_Quit();

    return 0;
}
