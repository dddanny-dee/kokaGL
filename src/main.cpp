#include "errorchecks.h"

#include "window/window.h"
#include "window/input.h"
// #include "window/ui.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include "engine/renderer/metal/metalrenderer.h"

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
    MetalRenderer renderer(window, 2);

	Input input(window);
    Framepacer framepacer;
	Scene scene("data/scene.json", false);
    scene.SetPrimaryCamera(0);

    renderer.Init(*scene.ModelList()[0].get());
    
    glm::vec3 rot = scene.ModelList()[0]->EulerRotation(); // Must be in radians

    glm::mat4 scale = glm::scale(glm::mat4(1.0f), scene.ModelList()[0]->Scale());
    glm::mat4 rotate = glm::mat4(1.0f);
    rotate = glm::rotate(rotate, rot.x, glm::vec3(1.0f, 0.0f, 0.0f));
    rotate = glm::rotate(rotate, rot.y, glm::vec3(0.0f, 1.0f, 0.0f));
    rotate = glm::rotate(rotate, rot.z, glm::vec3(0.0f, 0.0f, 1.0f));
    glm::mat4 translate = glm::translate(glm::mat4(1.f), scene.ModelList()[0]->Position());

	while (window.Running())
	{
        framepacer.Start();

		window.PollEvents();

		input.Update(scene.PrimaryCamera(), framepacer.DeltaTime());

        renderer.Draw(
            scene.PrimaryCamera().ViewMatrix(),
            scene.PrimaryCamera().ProjectionMatrix(renderer.FbWidth(), renderer.FbHeight()),
            translate * rotate * scale
        );

		framepacer.End();
	}

    SDL_Quit();

    return 0;
}
