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
    
};

#endif