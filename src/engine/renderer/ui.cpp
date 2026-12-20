#include "ui.h"

DearUI::DearUI(Window& window, std::filesystem::path fontPath)
{
    this->window = &window;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = ".imgui.ini";
    
    /*
    if (std::filesystem::exists(fontPath)) {
        ImFont* font = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 18);
    }
    */

}

DearUI::~DearUI()
{
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

#if(__APPLE__)
    DearUIMetal::DearUIMetal(Window& window, std::filesystem::path fontPath, MetalRenderer& renderer) : DearUI(window, fontPath)
    {
        ImGui_ImplMetal_Init(&renderer.device);
        ImGui_ImplSDL3_InitForMetal(window.Get());
        rpd = renderer.primitivePass->descriptor;
    }

    void DearUIMetal::NewFrame()
    {
        ImGui_ImplSDL3_ProcessEvent(&window->Event());
        ImGui_ImplMetal_NewFrame(rpd);
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
    }

    void DearUIMetal::Begin()
    {
        ImGui::Begin("ProgressR");
        if (ImGui::Button("Send message to scene")) {
        }
    }

    void DearUIMetal::EndFrame()
    {
        ImGui::Render();
    }

    ImDrawData* DearUIMetal::DrawData()
    {
        return ImGui::GetDrawData();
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