#include "renderinterface.h"

using namespace ProgressR::Uniform;

RenderInterface::RenderInterface(
    Scene& scene,
    WindowMetal& window,
    Framepacer& framepacer,
    DearUIMetal& ui,
    MetalRenderer &renderer
)
{
    this->scene = &scene;
    this->window = &window;
    this->framepacer = &framepacer;
    this->ui = &ui;
    this->renderer = &renderer;
}

void RenderInterface::AllocateDrawable() {
    for (auto& model : scene->ModelList()) {
        std::vector<DrawableHandles> primitives;
        for (auto& primitive : model->RenderData()) {
            primitives.emplace_back(renderer->AllocateDrawable(primitive));
        }
        handles.push_back(primitives);
    }
}

void RenderInterface::UpdateUniforms() {
    for (int i = 0; i < scene->LampList().size(); ++i) {
        ProgressR::Uniform::Light light;
        const auto& color = scene->LampList().at(i)->Color();
        const auto& position = scene->LampList().at(i)->Position();
        light.color_draw = color; 
        light.pos_type = {position, 0.f};
        lights.at(i) = light;
    }
    renderer->SetLightUniforms(lights);

    ProgressR::Uniform::Camera cameraUniforms = {
        scene->PrimaryCamera().View(),
        scene->PrimaryCamera().InverseView(),
        scene->PrimaryCamera().Projection(window->PixelWidth(), window->PixelHeight()),
        scene->PrimaryCamera().InverseProjection()
    };
    renderer->SetCameraUniforms(cameraUniforms);

    ProgressR::Uniform::Window windowUniforms = {
        framepacer->Time(),
        window->CursorXNorm(),
        window->CursorYNorm(),
        window->PixelWidth(),
        window->PixelHeight(),
        ui->shaderControl
    };
    renderer->SetWindowUniforms(windowUniforms);
}

void RenderInterface::Draw() {

    renderer->BeginFrame();

        renderer->BeginShadowPass();
        for (int i = 0; i < handles.size(); ++i) {
            if (!scene->ModelList().at(i)->Visible()) continue;
            for (int j = 0; j < handles.at(i).size(); ++j) {
                renderer->EncodeShadowPass(
                    handles.at(i).at(j),
                    scene->ModelList().at(i)->WorldModelMatrix()
                );
            }
        }
        renderer->EndShadowPass();

        renderer->BeginMainPass();
        for (int i = 0; i < handles.size(); ++i) {
            if (!scene->ModelList().at(i)->Visible()) continue;
            for (int j = 0; j < handles.at(i).size(); ++j) {
                renderer->EncodeMainPass(
                    handles.at(i).at(j),
                    scene->ModelList().at(i)->WorldModelMatrix()
                );
            }
        }
        ui->NewFrame();
        ui->Begin(*window, *framepacer, *scene);
        ui->EndFrame();
        renderer->EndMainPass();

    renderer->EndFrame();
}