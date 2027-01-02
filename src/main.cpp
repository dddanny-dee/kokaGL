#include "SDL3/SDL_main.h"

#include "platforms.h"

#include "window/event.h"
#include "window/window.h"
#include "window/input.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"
#include "renderer/renderinterface.h"

int main(int argc, char *argv[]) {

    SDL_Init(SDL_INIT_EVENTS);
    SDL_Init(SDL_INIT_VIDEO);

    Event event;
    event.SetProgramPath();
    
    PlatformWindow window(1180, 820, "ProgressR");
    Scene scene("load/scene.json");
    scene.SetPrimaryCamera(0);
    Framepacer framepacer;
    PlatformRenderer renderer(window, "load/metal.json");
    PlatformUI ui(window, renderer);
    ui.SetFont("assets/fonts/Fredoka.ttf", 14, window.Scale());

    RenderInterface renderinterface(scene, window, framepacer, ui, renderer);
    renderinterface.AllocateDrawable();

    Input input("load/input.json");

	while (window.ShouldRun())
	{
        framepacer.Start();
        input.Reset();
        
        while (event.Poll()) {
            window.Update(event);
            ui.Update(event);
            input.Update(event);
        }

        if (window.Focused()) {
            renderinterface.UpdateUniforms();
            renderer.Update(window.PixelWidth(), window.PixelHeight());
            scene.PrimaryCamera().Update(window.PixelWidth(), window.PixelHeight());
            
            input.PropagateWindow(event, window);
            input.PropagateCameraMove(event, scene.PrimaryCamera(), framepacer.DeltaTime());
            input.PropagateCameraLook(scene.PrimaryCamera());
            
            renderinterface.Draw();
        }
        
		framepacer.End();
	}
    SDL_Quit();

    return 0;
}