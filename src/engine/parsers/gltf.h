#ifndef GLTF_H
#define GLTF_H

#include "engine/parsers/png.h"

#include "formats/defaultassets.hpp"
#include "formats/drawable.hpp"

#include "fastgltf/core.hpp"

    class ParseGLTF {
    public:
        ParseGLTF(const std::filesystem::path& path);
        
        ParseGLTF(const ParseGLTF&) = delete;
        ParseGLTF& operator=(const ParseGLTF&) = delete;
        ParseGLTF(ParseGLTF&&) = delete;
        ParseGLTF& operator=(ParseGLTF&&) = delete;
        ~ParseGLTF() = default;

        std::vector<ProgressR::Drawable> data;
    private:
    std::filesystem::path path;

    ProgressR::Texture::Image ShameTexture(ProgressR::Texture::PBRType type);
    void LoadShameModel();

    bool FilePathCheck();
    bool DataBufferCheck(const fastgltf::Expected<fastgltf::GltfDataBuffer>& databuffer);
    bool AssetCheck(const fastgltf::Expected<fastgltf::Asset>& loadedAsset);

    fastgltf::Parser parser;
    fastgltf::Asset asset;
    
    const std::vector<ProgressR::Vertex::PNU> ParseVertices(const fastgltf::Primitive& primitive);
    const std::vector<uint32_t> ParseIndices(const fastgltf::Primitive& primitive);
    ProgressR::Material ParseMaterial(const fastgltf::Primitive& primitive);

    const glm::vec3 ParsePosition(const fastgltf::Node &node) const;
    const glm::quat ParseOrientation(const fastgltf::Node &node) const;
    const glm::vec3 ParseScale(const fastgltf::Node &node) const;

    ProgressR::Texture::Image LoadTextureFromEmbedded(const std::size_t textureIndex, ProgressR::Texture::PBRType type);
};  

#endif