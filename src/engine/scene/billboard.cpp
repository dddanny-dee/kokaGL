#include "billboard.h"

#include <iostream>

Billboard::Billboard(const std::string& imgDir)
{
    ParsePNG png(imgDir, false);
    image.width = png.width;
    image.height = png.height;
    image.hash = png.hash;
    image.bytes = std::move(png.bytes);
}

const ProgressR::Texture::Image *Billboard::TexData() const
{
    return &image;
}