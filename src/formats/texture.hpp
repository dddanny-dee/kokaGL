#ifndef TEXTUREFORMAT_H
#define TEXTUREFORMAT_H

#include <string>
#include <vector>

namespace TextureFormat {

    enum class TexType {
        BaseColor,
        ORM,
        Normal
    };

    struct TextureData {
        int width;
        int height;
        unsigned int hash;
        TexType type;
        std::string name;
        std::vector<unsigned char> bytes;
    };
 
    // Default missing texture.
    inline std::vector<unsigned char> fallbackTexture = {
        227, 66, 107, 255,  
        66, 94, 135, 255,
        66, 94, 135, 255,
        227, 66, 107, 255
    };

    inline std::vector<unsigned int> quadIndices = {
        0, 1, 2,
        2, 3, 0
    };
};

#endif