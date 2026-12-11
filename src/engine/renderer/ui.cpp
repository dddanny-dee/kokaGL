#include "ui.h"

DearUI::~DearUI()
{
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

DearUIMetal::DearUIMetal(Window& window, MetalRenderer& renderer)
{
    this->window = &window;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplMetal_Init(&renderer.device);
    ImGui_ImplSDL3_InitForMetal(window.Get());
    rpd = renderer.defaultpass->descriptor;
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
    ImGui::Begin("Debug");
    ImGui::ShowDemoWindow();

}

void DearUIMetal::EndFrame()
{
    ImGui::End();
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
