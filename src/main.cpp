#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

#include "platforms.h"

#include "window/window.h"
#include "window/input.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

int main(int argc, char *argv[]) {

    SDL_Init(SDL_INIT_VIDEO);

    PlatformWindow window(1180, 820, "kokaGL");

    Scene scene("load/scene.json");
    scene.SetPrimaryCamera(0);

    Framepacer framepacer;
    PlatformRenderer renderer(window, "load/metal.json");
    PlatformUI ui(window, renderer);
    Input input(window, "load/input.json");
    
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

	while (window.Running())
	{
        framepacer.Start();

		window.PollEvents();

		input.UpdateCamera(window.Event(), *scene.CameraList().at(0), framepacer.DeltaTime());

        if (window.Focused()) {
            ProgressR::Uniform::Camera cameraUniforms = {
                scene.PrimaryCamera().View(),
                scene.PrimaryCamera().Projection(renderer.FbWidth(), renderer.FbHeight()),
                glm::mat4(1.f),
                glm::mat4(1.f),
            };
            renderer.SetCameraUniforms(cameraUniforms);

            ProgressR::Uniform::Window windowUniforms = {
                window.CursorX(),
                window.CursorY(),
                static_cast<uint32_t>(framepacer.Time()),
                0,
                renderer.FbWidth(),
                renderer.FbWidth()
            };
            renderer.SetWindowUniforms(windowUniforms);
            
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
                ui.NewFrame();
                ui.Begin(framepacer, scene);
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
