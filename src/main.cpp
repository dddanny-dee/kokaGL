#include "SDL3/SDL_main.h"

#include "platforms.h"

#include "window/event.h"
#include "window/window.h"
#include "window/input.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

int main(int argc, char *argv[]) {

    SDL_Init(SDL_INIT_EVENTS);
    SDL_Init(SDL_INIT_VIDEO);

    Event event;
    event.SetProgramPath();
    
    PlatformWindow window(1180, 820, "kokaGL");

    Scene scene("load/scene.json");
    scene.SetPrimaryCamera(0);

    Framepacer framepacer;

    PlatformRenderer renderer(window, "load/metal.json");
    PlatformUI ui(window, renderer);
    ui.SetFont("assets/fonts/Fredoka.ttf", 14, window.Scale());
    Input input("load/input.json");
    
    std::vector<std::vector<DrawableHandles>> handles;
    for (auto& model : scene.ModelList()) {
        std::vector<DrawableHandles> primitives;
        for (auto& primitive : model->RenderData()) {
            primitives.emplace_back(renderer.AllocateDrawable(primitive));
        }
        handles.push_back(primitives);
    }

    std::array<ProgressR::Uniform::Light,4> lights;
    for (int i = 0; i < scene.LampList().size(); ++i) {
        ProgressR::Uniform::Light light;
        const auto& color = scene.LampList().at(i)->Color();
        const auto& position = scene.LampList().at(i)->Position();
        light.color_draw = color; 
        light.pos_type = {position, 0.f};
        lights.at(i) = light;
    }
    renderer.SetLightUniforms(lights);

	while (window.ShouldRun())
	{
        input.Reset();
        
        while (event.Poll()) {
            window.Update(event);
            ui.Update(event);
            input.Update(event);
        }

        if (window.Focused()) {

            framepacer.Start();
            renderer.Update(window.PixelWidth(), window.PixelHeight());
            scene.PrimaryCamera().Update(window.PixelWidth(), window.PixelHeight());
            
            input.PropagateWindow(event, window);
            input.PropagateCameraMove(event, scene.PrimaryCamera(), framepacer.DeltaTime());
            input.PropagateCameraLook(event, scene.PrimaryCamera());

            ProgressR::Uniform::Camera cameraUniforms = {
                scene.PrimaryCamera().View(),
                scene.PrimaryCamera().InverseView(),
                scene.PrimaryCamera().Projection(window.PixelWidth(), window.PixelHeight()),
                scene.PrimaryCamera().InverseProjection()
            };
            renderer.SetCameraUniforms(cameraUniforms);

            ProgressR::Uniform::Window windowUniforms = {
                framepacer.Time(),
                window.CursorXNorm(),
                window.CursorYNorm(),
                window.PixelWidth(),
                window.PixelHeight(),
                ui.shaderControl
            };
            renderer.SetWindowUniforms(windowUniforms);
            
            renderer.BeginFrame();

                renderer.BeginShadowPass();
                for (int i = 0; i < handles.size(); ++i) {
                    if (!scene.ModelList().at(i)->Visible()) continue;
                    for (int j = 0; j < handles.at(i).size(); ++j) {
                        renderer.EncodeShadowPass(
                            handles.at(i).at(j),
                            scene.ModelList().at(i)->WorldModelMatrix()
                        );
                    }
                }
                renderer.EndShadowPass();

                renderer.BeginMainPass();
                for (int i = 0; i < handles.size(); ++i) {
                    if (!scene.ModelList().at(i)->Visible()) continue;
                    for (int j = 0; j < handles.at(i).size(); ++j) {
                        renderer.EncodeMainPass(
                            handles.at(i).at(j),
                            scene.ModelList().at(i)->WorldModelMatrix()
                        );
                    }
                }
                ui.NewFrame(event);
                ui.Begin(window, framepacer, scene);
                ui.EndFrame();
                renderer.EndMainPass();

            renderer.EndFrame();
        }
        
		framepacer.End();
	}
    SDL_Quit();

    return 0;
}