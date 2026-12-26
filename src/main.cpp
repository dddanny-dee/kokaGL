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
    PlatformWindow window(1180, 820, "kokaGL");

    Scene scene("load/scene.json");
    scene.SetPrimaryCamera(0);

    Framepacer framepacer;
    PlatformRenderer renderer(window, "load/metal.json");
    PlatformUI ui(window, renderer);
    ui.SetFont("assets/fonts/Fredoka.ttf");
    Input input("load/input.json");
    
    std::vector<std::vector<PrimitiveHandles>> handles;
    for (auto& model : scene.ModelList()) {
        std::vector<PrimitiveHandles> primitives;
        for (auto& primitive : *model->RenderData()) {
            primitives.emplace_back(renderer.AllocatePrimitive(primitive));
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
        while (event.Poll()) {
            window.Update(event);
            // TODO: Input accumulation not finished.
            input.Update(event);
        }

        if (window.Focused()) {

            framepacer.Start();

            input.PropagateWindow(event, window);
            input.PropagateCameraMove(event, scene.PrimaryCamera(), framepacer.DeltaTime());
            input.PropagateCameraLook(event, scene.PrimaryCamera());

            renderer.Update(window.PixelWidth(), window.PixelHeight());

            ProgressR::Uniform::Camera cameraUniforms = {
                scene.PrimaryCamera().View(),
                scene.PrimaryCamera().Projection(window.PixelWidth(), window.PixelHeight()),
                glm::mat4(1.f),
                glm::mat4(1.f),
            };
            renderer.SetCameraUniforms(cameraUniforms);

            /*
            ProgressR::Uniform::Window windowUniforms = {
                window.CursorX(),
                window.CursorY(),
                static_cast<uint32_t>(framepacer.Time()),
                0,
                static_cast<float>(window.Width()),
                static_cast<float>(window.Height())
            };
            renderer.SetWindowUniforms(windowUniforms);
            */

            renderer.BeginFrame();

                for (int i = 0; i < handles.size(); ++i) {
                    for (int j = 0; j < handles.at(i).size(); ++j) {
                        renderer.EncodePrimitive(
                            handles.at(i).at(j),
                            scene.ModelList().at(i)->WorldModelMatrix()
                        );
                    }
                }
            
            /*
            ui.NewFrame(event);
            ui.Begin(window, framepacer, scene);
            ui.EndFrame();
            */

            renderer.EndEncode();
            renderer.EndFrame();
        }
        
		framepacer.End();
	}
    SDL_Quit();

    return 0;
}