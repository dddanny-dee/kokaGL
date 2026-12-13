#include "texturecache.h"

TextureMap::TextureMap(const bool verbose)
:
verbose(verbose)
{

}

std::shared_ptr<ProgressR::Texture::PBRImage> TextureMap::GetOrAdd(const ProgressR::Texture::PBRImage &textureData)
{
    if (isCachedAndAlive(textureData.hash)) {
        return Get(textureData.hash);
    } else {
        return Add(textureData);
    }
}

// Checks if the hash exists in the map, also checks if the stored pointer has expired and deletes it. 
bool TextureMap::isCachedAndAlive(unsigned int texHash)
{
	auto it = cache.find(texHash);
	if (it == cache.end()) {
		return false;
	}
	if (it->second.expired()) {
		cache.erase(it);
		return false;
	}
	return true;
}

/*
// Adds a texture to be observed by the pool while buffering it to the GPU
std::shared_ptr<ProgressR::Texture::PBRImage> TextureMap::Add(const ProgressR::Texture::PBRImage& textureData)
{
	if (cache.find(textureData.hash) == cache.end()) {
		std::shared_ptr<ProgressR::Texture::PBRImage> buffer = std::make_shared<ProgressR::Texture::PBRImage>();
		buffer->GenRGBATexture(textureData.type, textureData.bytes.data(), textureData.width, textureData.height);
		cache.insert({textureData.hash, buffer});

        if(verbose) std::cout << "[VERBOSE][Texturepool] Inserted " << textureData.name << " into cache with hash of: " << textureData.hash << std::endl;
		
		return buffer;
	}

    throw std::runtime_error("[ERROR][TextureMap] Attempted to add a texture whose texHash already exists");
}
*/

// Gets a live Texture for the hash, or the fallback if missing/expired.
std::shared_ptr<ProgressR::Texture::PBRImage> TextureMap::Get(unsigned int texHash)
{
	if (!texHash) std::cerr << "[WARN][TextureMap] A model requested a hash of 0, this is likely from a failed parse." << std::endl; 

    auto it = cache.find(texHash);
    if (it != cache.end()) {
        std::shared_ptr<ProgressR::Texture::PBRImage> tex = it->second.lock();
        
		if (verbose) std::cout << "[VERBOSE][TextureMap] Hit cache: " << texHash << std::endl;

        if (tex) return tex; // present and alive
    }

    throw std::runtime_error("[ERROR][TextureMap] Tried to get a Texture with an invalid hash");
}
