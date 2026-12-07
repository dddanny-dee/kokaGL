#ifndef GLTF_H
#define GLTF_H

#include "formats/placeholders.hpp"
#include "formats/primitive.hpp"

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

class ParseGLTF {
public:
    ParseGLTF(const std::string& modelDir);
    std::vector<ProgressR::Primitive::PBR> data;
protected:
    ProgressR::Texture::PBRImage ShameTexture(ProgressR::Texture::PBRType type);
    void LoadShameModel();

    bool FilePathCheck();
    bool DataBufferCheck(const fastgltf::Expected<fastgltf::GltfDataBuffer>& databuffer);
    bool AssetCheck(const fastgltf::Expected<fastgltf::Asset>& loadedAsset);
    
    const std::vector<ProgressR::Vertex::PNU> ParseVertices(const fastgltf::Primitive& primitive);
    const std::vector<unsigned int> ParseIndices(const fastgltf::Primitive& primitive);
    const std::vector<ProgressR::Texture::PBRImage> ParseTextureList(const fastgltf::Primitive& primitive);

    const glm::vec3 ParsePosition(const fastgltf::Node &node) const;
    const glm::quat ParseOrientation(const fastgltf::Node &node) const;
    const glm::vec3 ParseScale(const fastgltf::Node &node) const;

    void LoadTextureFromEmbedded(const std::size_t materialIndex, ProgressR::Texture::PBRType type, std::vector<ProgressR::Texture::PBRImage>& textures);
private:
    std::string modelDir;
    std::filesystem::path path;
    fastgltf::Parser parser;
    fastgltf::Asset asset;
};  

#endif