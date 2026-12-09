#include "shader.h"

Shader::Shader(
    MTL::Device& device,
    const char* filepath,
    const char* vertName,
    const char* fragName,
    NS::Error** error)
{
    std::ifstream file(filepath);
    std::stringstream ss;
    ss << file.rdbuf();
    std::string src = ss.str();

    library = device.newLibrary(
        NS::String::string(src.c_str(), NS::UTF8StringEncoding), nullptr, error);
    if (!library) {
        std::cerr << (*error)->localizedDescription()->utf8String() << std::endl;
    }

    vert = library->newFunction(NS::String::string(vertName, NS::UTF8StringEncoding));
    frag = library->newFunction(NS::String::string(fragName, NS::UTF8StringEncoding));
}

Shader::~Shader()
{
    library->release();
    vert->release();
    frag->release();
}