#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

#include "platforms.h"

#include "window/window.h"
#include "window/input.h"

#include "engine/runtime/framepacer.h"
#include "engine/scene/scene.h"

#include "engine/renderer/ui.h"

int main(int argc, char *argv[]) {

    SDL_Init(SDL_INIT_VIDEO);

    PlatformWindow window(1180, 820, "kokaGL");

    Scene scene("load/scene.json");
    scene.SetPrimaryCamera(0);

    Framepacer framepacer;
    PlatformRenderer renderer(window, "load/metal.json");
    PlatformUI ui(window, "assets/fonts/Fredoka.ttf", renderer);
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

        if (window.Focused()) {
            ProgressR::Uniform::Camera cameraUniforms = {
                scene.PrimaryCamera().View(),
                scene.PrimaryCamera().Projection(renderer.FbWidth(), renderer.FbHeight()),
                glm::mat4(1.f),
                glm::mat4(1.f),
            };
            renderer.SetCameraUniforms(cameraUniforms);

            ProgressR::Uniform::Window windowUniforms = {
                input.cursorX,
                input.cursorY,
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
                
                ui.NewFrame();
                    if (ImGui::BeginMainMenuBar()) {
                        if (ImGui::BeginMenu("File")) {
                            if (ImGui::MenuItem("Purge Models")) {
                                scene.PurgeModels();
                            }
                            ImGui::EndMenu();
                        }
                        if (ImGui::BeginMenu("Window")) {
                            // ui.SubmitWindowDimensionStats();
                            // ui.SubmitWindowFullscreenToggle();
                            // ui.SubmitWindowVsyncToggle();
                            // ImGui::Separator();
                            // ui.SubmitFramepacerStats(framepacer);
                            // ui.SubmitFramepacerEnterTargetFPS(framepacer);
                            ImGui::Text("FPS: %.2f",
                                framepacer.AvgFPS()
                            );
                            if (ImGui::Button("VSync On")) {
                                window.SetVSync(true);
                            }
                            if (ImGui::Button("VSync Off")) {
                                window.SetVSync(false);
                            }
                            ImGui::EndMenu();
                        }
                        if (ImGui::BeginMenu("Models")) {
                            /*
                            for (const auto& model : scene.ModelList()) {
                                ImGui::PushID(model.get());
                                if (ImGui::BeginMenu(model->name.c_str())) {
                                    ImGui::Checkbox("Draw", &model->wantsToBeDrawn);
                                    ImGui::EndMenu();
                                }
                                ImGui::PopID();
                            }
                            */
                            ImGui::EndMenu();
                        }
                        if (ImGui::BeginMenu("Cameras")) {
                            /*
                            int cameraCount = 0;
                            for (const auto& camera : scene.GetCameraList()) {
                                ++cameraCount;
                                std::string label = "Camera " + std::to_string(cameraCount);
                                if (ImGui::BeginMenu(label.c_str())) {
                                    ui.SubmitCameraStats(*camera); // Changed from GetPrimaryCamera()
                                    ImGui::Separator();
                                    ui.SubmitCameraEnterPlanes(*camera);
                                    ImGui::EndMenu();
                                }
                            }
                            */
                            ImGui::EndMenu();
                        }
                        if (ImGui::BeginMenu("Lights")) {
                            ImGui::EndMenu();
                        }
                        ImGui::EndMainMenuBar();
                    }
                ui.EndFrame();

                ImGui_ImplMetal_RenderDrawData(ui.DrawData(), renderer.commandBuffer, renderer.primitiveEncoder);

            renderer.EndEncode();
            renderer.EndFrame();
        }
        
		framepacer.End();
	}
    SDL_Quit();

    return 0;
}
