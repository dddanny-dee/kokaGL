#include "shader.h"

#include <fstream>
#include <sstream>
#include <print>

Shader::Shader(
    MTL::Device& device,
    std::filesystem::path path,
    const char* vertName,
    const char* fragName,
    NS::Error** error)
{
    std::ifstream file(path);
    std::stringstream ss;
    ss << file.rdbuf();
    std::string src = ss.str();

    library = device.newLibrary(NS::String::string(src.c_str(), NS::UTF8StringEncoding), nullptr, error);

    if (!library) {
        std::println("{}", (*error)->localizedDescription()->utf8String());
        assert(library);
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