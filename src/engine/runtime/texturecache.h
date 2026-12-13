#ifndef TEXTURECACHE_H
#define TEXTURECACHE_H

#include "formats/texture.hpp"

#include <memory>
#include <unordered_map>
#include <iostream>

class TextureMap{
public:
    TextureMap(const bool verbose = false);
    std::shared_ptr<ProgressR::Texture::PBRImage> GetOrAdd(const ProgressR::Texture::PBRImage& textureData);
protected:
    bool isCachedAndAlive(unsigned int texHash);
    // std::shared_ptr<ProgressR::Texture::PBRImage> Add(
        const ProgressR::Texture::PBRImage& textureData
    );
    std::shared_ptr<ProgressR::Texture::PBRImage> Get(unsigned int texHash);
private:
    const bool verbose;
    std::unordered_map<unsigned int, std::weak_ptr<ProgressR::Texture::PBRImage>> cache;
};

#endif