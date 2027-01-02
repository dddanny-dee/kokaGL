#include "scene.h"

#include <cassert>
#include <print>

using namespace nlohmann;
using namespace std;

Scene::Scene(const std::filesystem::path sceneDir)
{
    if (!std::filesystem::exists(sceneDir)) assert("[Scene] File not found");

    std::ifstream file;
    file.open(sceneDir);
    source = ordered_json::parse(file);
    file.close();

    LoadCameras();
    LoadLamps();
    LoadModels();
    LoadBillboards();
}

void Scene::Reload()
{
    cameras.clear();
    lamps.clear();
    models.clear();
    billboards.clear();

    // Skipping checking if path exists because constructors checks this already.
    std::ifstream file;
    file.open(sceneDir);
    source = nlohmann::ordered_json::parse(file);

    LoadCameras();
    LoadLamps();
    LoadModels();
    LoadBillboards();

    file.close();
}
/*
void Scene::SaveCurrentArrangement()
{
    nlohmann::ordered_json data;

    data["modelDir"] = source.at("modelDir");
    data["imgDir"] = source.at("imgDir");
    data["models"] = nlohmann::ordered_json::array();
    data["gizmos"] = nlohmann::ordered_json::array();

    // TODO: Pass through camera
    const auto& srcModels = source.at("models");
    for (size_t i = 0; i < models.size(); ++i) {
        nlohmann::ordered_json m = srcModels.at(i);
        glm::vec3 p = models[i]->Position();
        glm::vec3 r = models[i]->EulerRotation();
        m["position"] = { p.x, p.y, p.z };
        m["rotation"] = { r.x, r.y, r.z };
        data["models"].push_back(std::move(m));
    }
    const auto& srcGizmos = source.at("gizmos");
    for(size_t i = 0; i < gizmos.size(); ++i) {
        nlohmann::ordered_json g = srcGizmos.at(i);
        glm::vec3 p = gizmos[i]->Position();
        g["position"] = { p.x, p.y, p.z };
        data["gizmos"].push_back(std::move(g));
    }

    std::ofstream file(sceneDir);
    if (!file) throw std::runtime_error("[Scene] can't write manifest: " +   sceneDir);
    file << data.dump(2);
}
*/

// Saves some memory by clearing out CPU copy of parsed models.
void Scene::PurgeModels()
{
    for (auto& m : models) {
        m->DeleteRenderData();
    }
}

void Scene::SetPrimaryCamera(int primaryCameraIndex) 
{
    this->primaryCameraIndex = primaryCameraIndex; 
}

int Scene::PrimaryCameraIndex() const
{
    return primaryCameraIndex;
}

Camera& Scene::PrimaryCamera() const
{
    return *cameras.at(primaryCameraIndex).get();
}

const std::vector<std::unique_ptr<Camera>>& Scene::CameraList() const
{
    return cameras;
}

const std::vector<std::unique_ptr<Model>>& Scene::ModelList() const
{
    return models;
}

const std::vector<std::unique_ptr<Billboard>>& Scene::BillboardList() const
{
    return billboards;
}

const std::vector<std::unique_ptr<Lamp>> &Scene::LampList() const
{
    return lamps;
}

void Scene::LoadCameras()
{
    if (source.at("cameras").empty()) {
        std::println("[Scene] No cameras found, created one at origin.");
        cameras.emplace_back(std::make_unique<Camera>());
        return;
    }

    for (const auto& camera : source.at("cameras")) {
        auto& l = cameras.emplace_back(std::make_unique<Camera>());
        auto& p = camera.at("position");
        auto& r = camera.at("rotation");
        l->SetPosition({p[0], p[1], p[2]});
        l->SetEulerRotation({r[0], r[1], r[2]});
    }
    
    std::println("[Scene] Loaded: {} cameras.", cameras.size());
}

void Scene::LoadLamps()
{
    if (source.at("lamps").empty()) {
        std::println("[Scene] Lamps were read as empty.");
        return;
    }

    if (source.at("lamps").size() > 4) std::println("[Scene] More than 4 lights were found, only the first 4 are being passed to the renderer.");

    for (const auto& lamp : source.at("lamps")) {
        auto& l = lamps.emplace_back(std::make_unique<Lamp>());
        auto& c = lamp.at("color");
        auto& p = lamp.at("position");
        auto& r = lamp.at("rotation");
        l->SetColor({c[0], c[1], c[2], c[3]});
        l->SetPosition({p[0], p[1], p[2]});
        l->SetEulerRotation({r[0], r[1], r[2]});
    }

    std::println("[Scene] Loaded: {} lamps.", lamps.size());
}

void Scene::LoadModels()
{
    if (!std::filesystem::exists(std::filesystem::path(source.at("model_directory")))) println("(Scene) Invalid model path.");
    modelDir = std::filesystem::path(source.at("model_directory"));

    if (source.at("models").empty()) {
        println("(Scene) No models found.");
        return;
    };

    for (const auto& entry : source.at("models")) {
        auto& m = models.emplace_back(std::make_unique<Model>(modelDir / std::filesystem::path(entry.at("name"))));
        auto& p = entry.at("position");
        auto& r = entry.at("rotation");
        auto& s = entry.at("scale");
        m->SetPosition({p[0], p[1], p[2]});
        m->SetEulerRotation({r[0], r[1], r[2]});
        m->SetScale({s[0], s[1], s[2]});
    }

    std::println("[Scene] Loaded: {} models.", models.size());
}

void Scene::LoadBillboards()
{
    if (!std::filesystem::exists(std::filesystem::path(source.at("image_directory")))) println("(Scene) Invalid image directory.");
    imgDir = std::filesystem::path(source.at("image_directory"));

    if (source.at("billboards").empty()) {
        println("(Scene) No billboards found.");
        return;
    }

    for (const auto& entry : source.at("billboards")) {
        auto& g = billboards.emplace_back(std::make_unique<Billboard>(imgDir / std::filesystem::path(entry.at("name"))));
        auto& p = entry.at("position");
        g->SetPosition({p[0], p[1], p[2]});
    }

    std::println("[Scene] Loaded: {} billboads.", billboards.size());
}