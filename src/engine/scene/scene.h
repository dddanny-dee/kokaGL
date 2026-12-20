#ifndef SCENE_H
#define SCENE_H

#include "nlohmann/json.hpp"

#include "engine/scene/camera.h"
#include "engine/scene/model.h"
#include "engine/scene/gizmo.h"
#include "engine/scene/lamp.h"

#include "formats/uniforms.hpp"

#include <fstream>
#include <memory>
#include <vector>
#include <filesystem>

class Scene {
public:
    Scene();
    Scene(const std::filesystem::path sceneDir);
    void Reload();
    
    // void SaveCurrentArrangement();
    void PurgeModels();

    void SetPrimaryCamera(int cameraIndex);
    Camera &PrimaryCamera();

    const std::vector<std::unique_ptr<Camera>>& CameraList() const;
    const std::vector<std::unique_ptr<Lamp>>& LampList() const;
    const std::vector<std::unique_ptr<Model>>& ModelList() const;
    const std::vector<std::unique_ptr<Gizmo>>& GizmoList() const;

    ~Scene() = default;
protected:
    // TODO: Only one cameras supported
    void LoadCameras();
    void LoadLamps();
    void LoadModels();
    void LoadGizmos();
private:
    std::filesystem::path sceneDir;
    std::ifstream file;
    nlohmann::ordered_json source;

    std::string modelDir;
    std::string imgDir;

    std::vector<std::unique_ptr<Camera>> cameras;
    std::vector<std::unique_ptr<Lamp>> lamps;
    std::vector<std::unique_ptr<Model>> models;
    std::vector<std::unique_ptr<Gizmo>> gizmos;

    int cameraIndex;
};

#endif