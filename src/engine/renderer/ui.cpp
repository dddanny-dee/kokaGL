#include "ui.h"

#include <cassert>

DearUI::DearUI(Window& window) : window(window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = ".imgui.ini";
    
    if (!std::filesystem::exists(fontPath)) throw std::runtime_error("(UI) Font not found");
    ImFont* font = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 18);
}

DearUI::~DearUI()
{
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

#if(__APPLE__)
    DearUIMetal::DearUIMetal(Window& window, MetalRenderer& renderer) : DearUI(window)
    {
        this->renderer = &renderer;
        ImGui_ImplMetal_Init(&renderer.device);
        ImGui_ImplSDL3_InitForMetal(window.Get());
    }

    void DearUIMetal::NewFrame()
    {
        ImGui_ImplSDL3_ProcessEvent(&window.Event());
        ImGui_ImplMetal_NewFrame(rpd);
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    void DearUIMetal::Begin(Framepacer& framepacer, Scene& scene)
    {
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
    }

    void DearUIMetal::EndFrame()
    {
        // TODO: god awful state tracking that wont survive adding multiple render passes (and encoders)
        cmdb = renderer->commandBuffer;
        assert(cmdb);
        rpd = renderer->primitivePass->descriptor;
        assert(rpd);
        encoder = renderer->primitiveEncoder;
        assert(encoder);

        ImGui::Render();

        ImGui_ImplMetal_RenderDrawData(ImGui::GetDrawData(), cmdb, encoder);
    }

    DearUIMetal::~DearUIMetal()
    {
        ImGui_ImplMetal_Shutdown();
    }
#else
    DearUIOpenGL::DearUIOpenGL(WindowOpenGL& window, OpenGLRenderer &renderer)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui_ImplOpenGL3_Init();
        ImGui_ImplSDL3_InitForOpenGL(window.Get(), window.Context());
    }

    void DearUIOpenGL::NewFrame()
    {

    }

    void DearUIOpenGL::Begin()
    {

    }

    void DearUIOpenGL::EndFrame()
    {

    }

    DearUIOpenGL::~DearUIOpenGL()
    {
        ImGui_ImplOpenGL3_Shutdown();
    }
#endif