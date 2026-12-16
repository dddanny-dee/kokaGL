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
    
    std::vector<std::vector<PrimitiveHandles>> handles;
    for (auto& model : scene.ModelList()) {
        std::vector<PrimitiveHandles> primitives;
        for (auto& primitive : *model->RenderData()) {
            primitives.emplace_back(renderer.AllocatePrimitive(primitive));
        }
        handles.push_back(primitives);
    }

	while (window.Running())
	{
        framepacer.Start();

		window.PollEvents();

		input.UpdateCamera(*scene.CameraList().at(0), framepacer.DeltaTime());
    
        renderer.BeginFrame();
            for (int i = 0; i < handles.size(); ++i) {
                for (int j = 0; j < handles.at(i).size(); ++j) {
                    renderer.EncodePrimitive(
                        handles.at(i).at(j),
                        scene.PrimaryCamera().ViewMatrix(),
                        scene.PrimaryCamera().ProjectionMatrix(renderer.FbWidth(), renderer.FbHeight()),
                        scene.ModelList().at(i)->LocalModelMatrix()
                    );
                }
            }
            renderer.EndEncodePrimitive();
            
        renderer.EndFrame();
        
		framepacer.End();
	}
    SDL_Quit();

    return 0;
}
