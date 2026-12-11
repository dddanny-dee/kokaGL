#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"

#include "formats/texture.hpp"

#include <iostream>

class Texture
{
public:
    Texture();
    void GenRGBATexture(ProgressR::Texture::PBRType textype, const unsigned char* bytes, int imgWidth, int imgHeight);
    ProgressR::Texture::PBRType GetType() const;

    void Bind(GLuint texUnit) const;
    void Unbind() const;

    void Delete();
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
private:
    GLuint ID = 0;
    ProgressR::Texture::PBRImage texData;
    bool generationCheck = false;
};

#endif