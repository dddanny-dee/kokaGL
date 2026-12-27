#ifndef PNG_H
#define PNG_H

#include "stb/stb_img.h"
#include "math/hash.hpp"

#include <memory>

class ParsePNG {
public:
    ParsePNG(const std::string& pngDir, bool flipVertically = false);
    ParsePNG(const unsigned char* pngData, const int dataLength, bool flipVertically = false);
    
    ParsePNG(const ParsePNG&) = delete;
    ParsePNG& operator=(const ParsePNG&) = delete;
    ParsePNG(ParsePNG&&) = delete;
    ParsePNG& operator=(ParsePNG&&) = delete;
    ~ParsePNG() = default;
    
    std::vector<unsigned char> bytes;
    int width;
    int height;
    unsigned int hash;
    int size;
private:
    const int colorChannels = 4;
    // The second is called when the unique_ptr is deallocated. 
    // The best way I could describe what's happening here is that we are effectively
    // converting a callable function into the second type at compile time.
    std::unique_ptr<unsigned char[], decltype([](unsigned char* p){stbi_image_free(p);})> data;
    bool flipVertically = false;
};

#endif