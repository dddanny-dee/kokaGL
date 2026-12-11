#include "openglrenderer.h"

OpenGLRenderer::OpenGLRenderer(const std::string& configDir, const Scene& scene) :
scene(&scene),
viewportBlock(sizeof(viewportUBO), 0),
lightBlock(sizeof(lightUBO), 1)
{
    ParseConfig(configDir);
    CreateShaders();
    CreateViewport();
    CreateMesh();
    CreateBillboard();
    
    LinkViewportUniformBlock();
    LinkLightUniformBlock();    
}

void OpenGLRenderer::Clear(glm::vec4 rgba)
{
    glClearColor(rgba.r, rgba.g, rgba.b, rgba.a);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void OpenGLRenderer::DrawModels()
{
    for (auto& instance : meshRenderQueue) {
        for (const auto& texture : meshTextureGroups[instance.textureGroupOffset]) {
            texture->Bind(std::to_underlying(texture->GetType()));
        }

        auto worldMatrix = MatrixOps::TRSMatrix(
            instance.owner->Position(),
            instance.owner->Orientation(),
            instance.owner->Scale()
        );

        auto localMatrix = MatrixOps::TRSMatrix(
            instance.position,
            instance.orientation,
            instance.scale
        );

        auto modelMatrix = worldMatrix * localMatrix;

        meshes[instance.meshOffset]->Draw(
            *instance.shader,
            modelMatrix
        );
    }
}

void OpenGLRenderer::DrawGizmo()
{
    Shader& shader = GetShaderByName("bb_default");
    for (size_t i = 0; i < billboards.size(); ++i) {
        billboardTextures[i]->Bind(std::to_underlying(billboardTextures[i]->GetType()));

        billboards[i]->Draw(
            shader,
            scene->GizmoList()[i]->Position(),
            glm::vec2({1, 1})
        );
    }
}

void OpenGLRenderer::RebuildScene()
{
    meshes.clear();
    billboards.clear();

    meshTextureGroups.clear();
    billboardTextures.clear();

    meshRenderQueue.clear();
    billboardRenderQueue.clear();

    CreateMesh();
    CreateBillboard();
}

void OpenGLRenderer::UpdateUniforms(int fbWidth, int fbHeight)
{
    // TODO: To reiterate, only the targets the first camera in a scene.
    UpdateViewportUBO(fbWidth, fbHeight);
    UpdateLightUBO();
}

OpenGLRenderer::~OpenGLRenderer()
{}

void OpenGLRenderer::ParseConfig(const std::string &configDir)
{
    std::ifstream file(configDir);
    if (!file.is_open()) {
        throw std::runtime_error("[FATAL][OpenGLRenderer] can't open manifest: " + configDir);
    }
    source = nlohmann::ordered_json::parse(file);
}

void OpenGLRenderer::CreateShaders()
{
    auto shaderDir = std::string(source.at("shaderDir"));

    if(source.find("mesh_fallback") == source.end())  {
        throw std::runtime_error("FATAL][OpenGLRenderer] Please provide a fallback shader for mesh");
    } else {
        shaders.emplace_back(std::make_unique<Shader>(
            shaderDir + std::string(source.at("mesh_fallback")) + std::string(".vert"),
            shaderDir + std::string(source.at("mesh_fallback")) + std::string(".frag")
        ));
    };

    for (const auto& shaderEntry : source.at("shaders")) {
        // Create shaders
        auto shader = std::make_unique<Shader>(
            shaderDir + std::string(shaderEntry.at("name")) + std::string(".vert"),
            shaderDir + std::string(shaderEntry.at("name")) + std::string(".frag")
        );

        if (shaderEntry.find("texunits") == shaderEntry.end()) {
            std::cerr << "[WARNING][OpenGLRenderer] No texture bindings specified for: " << shaderEntry.at("name") << "\n";
        } else {
            // Texture uniform bindings
            for (const auto& texEntry : shaderEntry.at("texunits")) {
                shader->UploadUni(std::string(texEntry.at("type")), int(texEntry.at("unit")));
            }
        }

        // Emplace back shader
        shaders.emplace_back(std::move(shader));
    }
}

void OpenGLRenderer::CreateViewport()
{
    for (const auto& c : scene->CameraList()) {
        viewports.emplace_back(std::make_unique<Viewport>());
    }
}

void OpenGLRenderer::CreateMesh()
{
    for (const auto& model : scene->ModelList()) {
        // for every mesh
        for (const auto& renderData : *model->RenderData()) {
            // push back into a mesh group's vertices and indices
            auto mesh = std::make_unique<Mesh> (
                renderData.vertices,
                renderData.indices
            );
            meshes.emplace_back(std::move(mesh));
            
            // create a group for each texture of a mesh.
            std::vector<std::shared_ptr<Texture>> textureGroup;
            for (const auto texture : renderData.textures) {
                // Run through deduplicator
                textureGroup.emplace_back(meshTextureMap.GetOrAdd(texture));
            }
            meshTextureGroups.emplace_back(std::move(textureGroup));

            MeshRenderInstance entry;
            entry.owner = &*model;
            // TODO: hardcoded to phong shader
            entry.shader = &GetShaderByName("mesh_phong");
            entry.meshOffset = meshes.size() - 1;
            entry.textureGroupOffset = meshTextureGroups.size() - 1;

            entry.position = renderData.position;
            entry.orientation = renderData.orientation;
            entry.scale = renderData.scale;

            meshRenderQueue.push_back(entry);
        }
    }
}

void OpenGLRenderer::CreateBillboard()
{
    for (const auto& g : scene->GizmoList()) {
        billboardTextures.push_back(billboardTextureMap.GetOrAdd(*g->TexData()));
        billboards.emplace_back(std::make_unique<Billboard>());
    }
}

Shader& OpenGLRenderer::GetShaderByName(const std::string& name)
{
    for (size_t i = 0; i < shaders.size(); ++i) {
        if (shaders[i]->GetName() == name) return *shaders[i];
    }
    std::cerr << "[ERROR][OpenGLRenderer] Unknown shader requested: " << name << ", defaulting to: " << shaders[0] << std::endl;
    return *shaders[0];
}

void OpenGLRenderer::LinkViewportUniformBlock()
{
    for (int i = 0; i < shaders.size(); ++i) {
        GLuint blockIndex = shaders[i]->GetUniformBlockIndex("viewportUBO");
        if (blockIndex != GL_INVALID_INDEX) {
            viewportBlock.LinkBlock(*shaders[i], blockIndex);
        }
    }
}

void OpenGLRenderer::LinkLightUniformBlock()
{
    for (int i = 0; i < shaders.size(); ++i) {
        GLuint blockIndex = shaders[i]->GetUniformBlockIndex("lightUBO");
        if (blockIndex != GL_INVALID_INDEX) {
            lightBlock.LinkBlock(*shaders[i], blockIndex);
        }
    }
}

void OpenGLRenderer::UpdateViewportUBO(int fbWidth, int fbHeight)
{
    for (auto& v : viewports) {
        v->Resize(fbWidth, fbHeight);
        viewportBlock.Update(viewportUBO{
            scene->CameraList()[0]->ProjectionMatrix(fbWidth, fbHeight),
            MatrixOps::RotationInverseMatrix(scene->CameraList()[0]->Orientation()),
            scene->CameraList()[0]->Position(),
            0.f
        });
    }
}

void OpenGLRenderer::UpdateLightUBO()
{
    // TODO: yes i know this can overflow
    int i = 0;
    Light light[4];
    for (const auto& entry : scene->LampList()) {
        light[i] = {
            entry->Color(),
            entry->Position(),
            0,
            entry->EulerRotation(),
            0
        };
        ++i;
    }
    lightBlock.Update(light);
}