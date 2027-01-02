#ifndef SCENE_H
#define SCENE_H

#include "nlohmann/json.hpp"

#include "engine/scene/camera.h"
#include "engine/scene/model.h"
#include "engine/scene/billboard.h"
#include "engine/scene/lamp.h"

#include <filesystem>
#include <fstream>
#include <memory>
#include <vector>

class Scene {
public:
    Scene(const std::filesystem::path sceneDir);
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(Scene&&) = delete;
    ~Scene() = default;

    void Reload();
    // void SaveCurrentArrangement();
    void PurgeModels();

    void SetPrimaryCamera(int primaryCameraIndex);
    int PrimaryCameraIndex() const;
    Camera &PrimaryCamera() const;

    const std::vector<std::unique_ptr<Camera>>& CameraList() const;
    const std::vector<std::unique_ptr<Lamp>>& LampList() const;
    const std::vector<std::unique_ptr<Model>>& ModelList() const;
    const std::vector<std::unique_ptr<Billboard>>& BillboardList() const;

protected:
    void LoadCameras();
    void LoadLamps();
    void LoadModels();
    void LoadBillboards();
private:
    std::filesystem::path sceneDir;
    nlohmann::ordered_json source;

    std::filesystem::path modelDir;
    std::filesystem::path imgDir;

    std::vector<std::unique_ptr<Camera>> cameras;
    std::vector<std::unique_ptr<Lamp>> lamps;
    std::vector<std::unique_ptr<Model>> models;
    std::vector<std::unique_ptr<Billboard>> billboards;

    int primaryCameraIndex;
};

#endif