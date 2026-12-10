#include "ui.h"

DearUIMetal::DearUIMetal(Window& window, MetalInstance& instance)
{
    this->window = &window;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplMetal_Init(instance.device);
    ImGui_ImplSDL3_InitForMetal(window.Get());
}

void DearUIMetal::NewFrame()
{
    // ImGui_ImplMetal_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Debug", nullptr);
}

void DearUIMetal::Draw()
{
    ImGui::End();
    ImGui::Render();
    ImGui::GetDrawData();
}

DearUIMetal::~DearUIMetal()
{
    
}
