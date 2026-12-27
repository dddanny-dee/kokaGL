#include "gltf.h"

#include "fastgltf/tools.hpp"

#include "glm/gtc/type_ptr.hpp"

#include <print>
#include <utility>

using namespace ProgressR;

ParseGLTF::ParseGLTF(const std::filesystem::path& path)
{
    this->path = path;
    if (!FilePathCheck()) return;

    auto databuffer = fastgltf::GltfDataBuffer::FromPath(path);
    if (!DataBufferCheck(databuffer)) return;

    auto loadedAsset = this->parser.loadGltf(databuffer.get(), path.parent_path(), fastgltf::Options::LoadExternalBuffers);
    if (!AssetCheck(loadedAsset)) return;
    asset = std::move(loadedAsset.get());

    for (const auto& node : asset.nodes) {
        // TODO: Probably should just return shame model.
        if (!node.meshIndex.has_value()) throw std::runtime_error("[ERROR][ParseGLTF] Nodes have no meshes");
        // at that node, get the mesh we want to modify.
        auto meshIndex = node.meshIndex.value();
        // at this mesh, loop throuxh the span of it's primitives
        for (const auto& primitive : asset.meshes[meshIndex].primitives) {
            ProgressR::Drawable drawable;

            // at this primitive, get the relevant vertices
            drawable.geometry.vertices = ParseVertices(primitive);
            drawable.geometry.indices = ParseIndices(primitive);
            drawable.material = ParseMaterial(primitive);
            // because primitives don't have their own transform, get the transform at the currently visited node.
            drawable.transform.position = ParsePosition(node);
            drawable.transform.orientation = ParseOrientation(node);
            drawable.transform.scale = ParseScale(node);
            data.emplace_back(std::move(drawable));
        }
    }
}

ProgressR::Texture::Image ParseGLTF::ShameTexture(ProgressR::Texture::PBRType type)
{
    return {
        2,
        2,
        static_cast<uint32_t>(std::to_underlying(type)),
        type,
        ProgressR::DefaultAssets::fallbackTexture
    };
}

void ParseGLTF::LoadShameModel()
{
    ProgressR::Drawable drawable;
    drawable.geometry.vertices = ProgressR::DefaultAssets::cubeVertex;
    drawable.geometry.indices = ProgressR::DefaultAssets::cubeIndex;
    drawable.material.textures[0] = ShameTexture(ProgressR::Texture::PBRType::BaseColor);
    drawable.material.textures[1] = ShameTexture(ProgressR::Texture::PBRType::ORM);
    drawable.material.textures[2] = ShameTexture(ProgressR::Texture::PBRType::Normal);

    data.emplace_back(std::move(drawable));
}

bool ParseGLTF::FilePathCheck()
{
    if (!std::filesystem::exists(path)) {
        std::println("(ParseGLTF) Invalid model path: {}", std::string(path));
        LoadShameModel();
        return false;
    }
    return true;
}

bool ParseGLTF::DataBufferCheck(const fastgltf::Expected<fastgltf::GltfDataBuffer>& databuffer)
{
    if (databuffer.error() != fastgltf::Error::None) {
        std::println("(ParseGLTF) Databuffer error in model: {}", std::string(path));
        LoadShameModel();
        return false;
    }
    return true;
}

bool ParseGLTF::AssetCheck(const fastgltf::Expected<fastgltf::Asset>& loadedAsset)
{
    if (loadedAsset.error() != fastgltf::Error::None) {
        std::println("(ParseGLTF) Databuffer error in model: {}", std::string(path));
        std::println("{}", fastgltf::getErrorMessage(loadedAsset.error()));
        LoadShameModel();
        return false;
    }

    // Complain if more than one scene exists.
    if (asset.scenes.size() > 1) {
        std::println("(ParseGLTF) More than one scene found in: {}", std::string(path));
    };
    return true;
}

const std::vector<ProgressR::Vertex::PNU> ParseGLTF::ParseVertices(const fastgltf::Primitive& primitive)
{
    std::vector<ProgressR::Vertex::PNU> vertices;

    const fastgltf::Attribute* posAttr = primitive.findAttribute("POSITION");
    const fastgltf::Accessor& posAccessor = asset.accessors[posAttr->accessorIndex];

    vertices.resize(posAccessor.count);

    for (size_t i = 0; i < posAccessor.count; ++i) {
        auto pos = fastgltf::getAccessorElement<fastgltf::math::fvec3>(asset, posAccessor, i);
        vertices[i].position = {pos.x(), pos.y(), pos.z()};
    }

    const fastgltf::Attribute* normalAttribute = primitive.findAttribute("NORMAL");
    const fastgltf::Accessor& normalAccessor = asset.accessors[normalAttribute->accessorIndex];
    for (size_t i = 0; i < normalAccessor.count; ++i) {
        auto normal = fastgltf::getAccessorElement<fastgltf::math::fvec3>(asset, normalAccessor, i);
        vertices[i].normal = {normal.x(), normal.y(), normal.z()};
    } 

    const fastgltf::Attribute* uvAttribute = primitive.findAttribute("TEXCOORD_0");
    const fastgltf::Accessor& uvAccessor = asset.accessors[uvAttribute->accessorIndex];
    for (size_t i = 0; i < posAccessor.count; ++i) {
        auto uv = fastgltf::getAccessorElement<fastgltf::math::fvec2>(asset, uvAccessor, i);
        vertices[i].uv = {uv.x(), uv.y()};    
    }
    return vertices;
}

const std::vector<uint32_t> ParseGLTF::ParseIndices(const fastgltf::Primitive &primitive)
{
    std::vector<uint32_t> indices;

    const fastgltf::Accessor& idxAccessor = asset.accessors[primitive.indicesAccessor.value()];

    for (size_t i = 0; i < idxAccessor.count; ++i) {
        auto index = fastgltf::getAccessorElement<uint32_t>(asset, idxAccessor, i);
        indices.push_back(index);
    }
    
    return indices;
}

ProgressR::Material ParseGLTF::ParseMaterial(const fastgltf::Primitive& primitive)
{
    ProgressR::Material material;

    // Every slot starts as a fallback, and gets replaced if the model has a texture for it.
    material.textures[0] = ShameTexture(ProgressR::Texture::PBRType::BaseColor);
    material.textures[1] = ShameTexture(ProgressR::Texture::PBRType::ORM);
    material.textures[2] = ShameTexture(ProgressR::Texture::PBRType::Normal);

    // No material case
    if (!primitive.materialIndex.has_value()) {
        std::println("(ParseGLTF) No material found in model: {}", std::string(path));
        return material;
    }

    const auto& source = asset.materials[primitive.materialIndex.value()];

    material.roughness = source.pbrData.roughnessFactor;
    material.metallic = source.pbrData.metallicFactor;

    if (source.pbrData.baseColorTexture.has_value()) {
        material.textures[0] = LoadTextureFromEmbedded(
            source.pbrData.baseColorTexture.value().textureIndex,
            ProgressR::Texture::PBRType::BaseColor
        );
    }

    if (source.pbrData.metallicRoughnessTexture.has_value()) {
        material.textures[1] = LoadTextureFromEmbedded(
            source.pbrData.metallicRoughnessTexture.value().textureIndex,
            ProgressR::Texture::PBRType::ORM
        );
    }

    if (source.normalTexture.has_value()) {
        material.textures[2] = LoadTextureFromEmbedded(
            source.normalTexture.value().textureIndex,
            ProgressR::Texture::PBRType::Normal
        );
    }

    return material;
}

const glm::vec3 ParseGLTF::ParsePosition(const fastgltf::Node &node) const
{
    const auto meshTf = std::get_if<fastgltf::TRS>(&node.transform);
    if (!meshTf) return {0.0f, 0.0f, 0.0f};
    auto position = glm::make_vec3(meshTf->translation.data());
    return position;
}

const glm::quat ParseGLTF::ParseOrientation(const fastgltf::Node &node) const
{
    const auto meshTf = std::get_if<fastgltf::TRS>(&node.transform);
    if (!meshTf) return {1.0f, 0.0f, 0.0f, 0.0f}; 
    // GLM breaks quaternion notation where X Y Z W is standard for blender and gltf and W X Y Z is glm's notation. 
    return {meshTf->rotation.w(), meshTf->rotation.x(), meshTf->rotation.y(), meshTf->rotation.z()};
}

const glm::vec3 ParseGLTF::ParseScale(const fastgltf::Node &node) const
{
    const auto meshTf = std::get_if<fastgltf::TRS>(&node.transform);
    if (!meshTf) return {1.0f, 1.0f, 1.0f};
    auto scale = glm::make_vec3(meshTf->scale.data());
    return scale;
}

ProgressR::Texture::Image ParseGLTF::LoadTextureFromEmbedded(const std::size_t textureIndex, ProgressR::Texture::PBRType type)
{
    ProgressR::Texture::Image texture;

    const auto& imageIndex = asset.textures[textureIndex].imageIndex.value();
    const auto& imageData = asset.images[imageIndex].data;

    auto* bufferView = std::get_if<fastgltf::sources::BufferView>(&imageData);
    if (!bufferView) throw std::runtime_error("[ERROR][ParseGLTF]Texture is not embedded in glb");
    const auto& view = asset.bufferViews[bufferView->bufferViewIndex];
    const auto& buffer = asset.buffers[view.bufferIndex];
    auto* arr = std::get_if<fastgltf::sources::Array>(&buffer.data);
    if (!arr) throw std::runtime_error("[ERROR][ParseGLTF] buffer not loaded");
    const std::byte* start = arr->bytes.data() + view.byteOffset;
    std::size_t size = view.byteLength;
    
    ParsePNG loaded(reinterpret_cast<const unsigned char*>(start), size);

    texture.width = loaded.width;
    texture.height = loaded.height;
    texture.hash = loaded.hash;
    texture.type = type;
    texture.bytes = std::move(loaded.bytes);

    return texture;
}
