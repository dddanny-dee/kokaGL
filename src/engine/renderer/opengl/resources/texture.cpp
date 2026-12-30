#include "texture.h"
#include "texture.h"
#include "texture.h"

Texture::Texture()
{
	glGenTextures(1, &ID);
}

void Texture::GenRGBATexture(ProgressR::Texture::PBRType textype, const unsigned char* bytes, int width, int height)
{
	texData.width = width;
	texData.height = height;
    texData.type = textype;

	if (!bytes) {
		std::cout << "empty bytes" << std::endl;
	} 

	if (width < 1 || height < 1) {
		std::cerr << "[WARN][Texture] Bizarre texture dimension: " << width << " " << height << std::endl;
	}
	if (bytes == nullptr) {
		std::cerr << "[ERROR][Texture] Texture bytes is null" << std::endl;
	}

	glBindTexture(GL_TEXTURE_2D,ID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	
	glTexImage2D (
		GL_TEXTURE_2D,
		0,
		GL_RGBA,
		width,
		height,
		0,
		GL_RGBA,
		GL_UNSIGNED_BYTE,
		bytes
	);

	generationCheck = true;
}

ProgressR::Texture::PBRType Texture::GetType() const
{
	return texData.type;
}

void Texture::Bind(GLuint texUnit) const
{
	GLuint unit = GL_TEXTURE0 + texUnit;
    glActiveTexture(unit);
    glBindTexture(GL_TEXTURE_2D,ID);
	if (!generationCheck) std::cerr << "[WARN][Texture] Texture:" << ID << " was bound, but not generated." << std::endl;
}

void Texture::Unbind() const
{
    glBindTexture(GL_TEXTURE_2D,0);
}

void Texture::Delete()
{
    if (ID != 0) {
		glDeleteTextures(1, &ID);
		ID = 0;
	} else {
		std::cerr << "[ERROR][Texture] Attempted to delete a texture with ID of 0" << std::endl;
	}
}

Texture::~Texture()
{
	Delete();
}