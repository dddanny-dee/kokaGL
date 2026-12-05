#ifndef GLTF_H
#define GLTF_H

#include "formats/placeholders.hpp"

#include "engine/parsers/png.h"

#include "fastgltf/core.hpp"
#include "fastgltf/tools.hpp"
#include "fastgltf/types.hpp"
#include "fastgltf/glm_element_traits.hpp"

#include "glm/gtx/quaternion.hpp"
#include "glm/gtc/type_ptr.hpp"

#include <string>
#include <iostream>
#include <filesystem>
#include <memory>
#include <utility>
#include <variant>

struct PrimitiveRenderData {
    std::vector<ProgressR::PNUVertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<ProgressR::TextureData> texData;
    glm::vec3 position = {0.f, 0.f, 0.f};
    glm::quat orientation = {1.f, 0.f, 0.f, 0.f};
    glm::vec3 scale = {1.f, 1.f, 1.f};
    // float pbrRoughness;
    // float pbrMetallic;
};

class ParseGLTF {
public:
    ParseGLTF(const std::string& modelDir);
    std::vector<PrimitiveRenderData> data;
protected:
    ProgressR::TextureData GetShameTexture(ProgressR::TexType texType);
    void LoadShameModel();

    bool FilePathCheck();
    bool DataBufferCheck(const fastgltf::Expected<fastgltf::GltfDataBuffer>& databuffer);
    bool AssetCheck(const fastgltf::Expected<fastgltf::Asset>& loadedAsset);
    
    const std::vector<ProgressR::PNUVertex> ParseVertices(const fastgltf::Primitive& primitive);
    const std::vector<unsigned int> ParseIndices(const fastgltf::Primitive& primitive);
    const std::vector<ProgressR::TextureData> ParseTextureList(const fastgltf::Primitive& primitive);

    const glm::vec3 ParsePosition(const fastgltf::Node &node) const;
    const glm::quat ParseOrientation(const fastgltf::Node &node) const;
    const glm::vec3 ParseScale(const fastgltf::Node &node) const;

    void LoadTextureFromEmbedded(const std::size_t materialIndex, ProgressR::TexType type, std::vector<ProgressR::TextureData>& textures);
private:
    std::string modelDir;
    std::filesystem::path path;
    fastgltf::Parser parser;
    fastgltf::Asset asset;
};  

#endif