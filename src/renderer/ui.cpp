#include "ui.h"

#include <algorithm>
#include <cassert>
#include <string>

#if(__APPLE__)
    #include <TargetConditionals.h>
#endif

void DearUI::SetFont(std::filesystem::path path, int magicNumber, float scale)
{   
    float pixels = scale * magicNumber; 
    ImGuiIO& io = ImGui::GetIO();
    if (std::filesystem::exists(path)) ImFont* font = io.Fonts->AddFontFromFileTTF(path.c_str(), pixels);
}

void DearUI::Update(Event& event)
{
    ImGui_ImplSDL3_ProcessEvent(GetEvent(event));
}

DearUI::DearUI()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = ".imgui.ini";
}

DearUI::~DearUI()
{
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

SDL_Window *DearUI::GetWindow(Window &window)
{
    return window.window;
}

SDL_Event *DearUI::GetEvent(Event &event)
{
    return &event.event;
}

void DearUI::SubmitWindowDimensionStats(const Window& window) const
{
    ImGui::Text("Window: %i / %i", window.Width(), window.Height());
    ImGui::Text("Cursor Position X: %.0f  Y: %.0f", window.CursorX(), window.CursorY());
    ImGui::Text("Framebuffer: %i / %i", window.PixelWidth(), window.PixelHeight());
}

void DearUI::SubmitWindowFullscreenToggle(Window& window)
{
    // Reads the window's own state so it stays in sync with the keybind.
    bool fullscreen = window.fullscreen;
    if (ImGui::Checkbox("Fullscreen", &fullscreen)) window.ToggleFullscreen();
}

void DearUI::SubmitFramepacerStats(const Framepacer& framepacer) const
{
    ImGui::Text("FPS: %.2f", framepacer.AvgFPS());
}

void DearUI::SubmitFramepacerEnterTargetFPS(Framepacer& framepacer)
{
    // 0 is uncapped
    ImGui::InputInt("Input FPS", &desiredFPS);
    desiredFPS = std::max(desiredFPS, 0);
    if (ImGui::Button("Apply FPS")) framepacer.SetTargetFramerate(desiredFPS);
}

void DearUI::SubmitModelMenu(const Scene& scene)
{
    for (const auto& model : scene.ModelList()) {
        ImGui::PushID(model.get());
        if (ImGui::BeginMenu(model->Name().c_str())) {
            bool visible = model->Visible();
            if (ImGui::Checkbox("Draw", &visible)) model->SetVisible(visible);
            ImGui::EndMenu();
        }
        ImGui::PopID();
    }
}

void DearUI::SubmitCameraMenu(Scene& scene)
{
    const auto& cameras = scene.CameraList();
    for (int i = 0; i < static_cast<int>(cameras.size()); ++i) {
        std::string label = "Camera " + std::to_string(i + 1);
        if (ImGui::BeginMenu(label.c_str())) {
            if (ImGui::RadioButton("Primary", scene.PrimaryCameraIndex() == i)) scene.SetPrimaryCamera(i);
            ImGui::Separator();
            SubmitCameraStats(*cameras[i]);
            ImGui::Separator();
            SubmitCameraEnterPlanes(*cameras[i]);
            ImGui::EndMenu();
        }
    }
}

void DearUI::SubmitCameraStats(const Camera& camera) const
{
    const auto position = camera.Position();
    const auto rotation = camera.EulerRotation();
    ImGui::Text("X: %.2f  Y: %.2f  Z: %.2f", position.x, position.y, position.z);
    ImGui::Text("rX: %.2f  rY: %.2f  rZ: %.2f", rotation.x, rotation.y, rotation.z);
}

void DearUI::SubmitCameraEnterPlanes(Camera& camera)
{
    float nearPlane = camera.NearPlane();
    float farPlane = camera.FarPlane();
    float fov = camera.FOV();

    // Near has to stay below far or the projection breaks.
    const auto clamp = ImGuiSliderFlags_AlwaysClamp;
    if (ImGui::DragFloat("Near", &nearPlane, 0.01f, 0.001f, farPlane - 0.01f, "%.3f", clamp)) camera.SetNearPlane(nearPlane);
    if (ImGui::DragFloat("Far", &farPlane, 1.f, nearPlane + 0.01f, 1000.f, "%.2f", clamp)) camera.SetFarPlane(farPlane);
    if (ImGui::DragFloat("FOV", &fov, 0.5f, 10.f, 170.f, "%.1f", clamp)) camera.SetFOV(fov);
}

void DearUI::SubmitShaderControl()
{
    ImGui::InputInt("Control", &shaderControl);
}

#if(__APPLE__)
    DearUIMetal::DearUIMetal(Window& window, MetalRenderer& renderer)
    {
        this->renderer = &renderer;
        ImGui_ImplMetal_Init(renderer.device);
        ImGui_ImplSDL3_InitForMetal(GetWindow(window));
    }

    void DearUIMetal::NewFrame(Event& event)
    {
        rpd = renderer->mainPass->descriptor;
        ImGui_ImplMetal_NewFrame(rpd);
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    void DearUIMetal::Begin(Window& window, Framepacer& framepacer, Scene& scene)
    {
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Purge Models")) {
                    scene.PurgeModels();
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Window")) {
                    SubmitWindowDimensionStats(window);
                    SubmitWindowFullscreenToggle(window);
                    SubmitVsyncToggle();
                ImGui::Separator();
                    SubmitFramepacerStats(framepacer);
                    SubmitFramepacerEnterTargetFPS(framepacer);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Models")) {
                    SubmitModelMenu(scene);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Cameras")) {
                    SubmitCameraMenu(scene);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Lights")) {
                    ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Shader")) {
                    SubmitShaderControl();
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    }

    void DearUIMetal::SubmitVsyncToggle()
    {
        // SDL's surface vsync only covers software surfaces, so this goes through the Metal layer.
        // The property only exists on macOS.
        #if TARGET_OS_OSX
        if (ImGui::Checkbox("Wait for Vsync", &vsync)) renderer->windowSurface->layer->setDisplaySyncEnabled(vsync);
        #endif
    }

    void DearUIMetal::EndFrame()
    {
        // TODO: god awful state tracking that wont survive adding multiple render passes (and encoders)
        cmdb = renderer->commandBuffer;
        assert(cmdb);
        rpd = renderer->mainPass->descriptor;
        assert(rpd);
        encoder = renderer->mainEncoder;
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

    DearUIOpenGL::~DearUIOpenGL()
    {
        ImGui_ImplOpenGL3_Shutdown();
    }
#endif