#ifndef TEXTUREMAP_H
#define TEXTUREMAP_H

#include "formats/texture.hpp"
#include "engine/renderer/opengl/resources/texture.h"

#include <memory>
#include <unordered_map>
#include <iostream>

class TextureMap
{
public:
    TextureMap(const bool verbose = false);
    std::shared_ptr<Texture> GetOrAdd(const ProgressR::Texture::PBRImage& textureData);
protected:
    bool isCachedAndAlive(unsigned int texHash);
    std::shared_ptr<Texture> Add(
        const ProgressR::Texture::PBRImage& textureData
    );
    std::shared_ptr<Texture> Get(unsigned int texHash);
private:
    const bool verbose;
    std::unordered_map<unsigned int, std::weak_ptr<Texture>> cache;
};

#endif