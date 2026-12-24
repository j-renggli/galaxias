#pragma once

#include <filesystem>
#include <vector>

namespace galaxias
{

enum class BindingType
{
    Uniform,
};

struct ShaderInfo
{
public:
    // TODO: Put files in <shader_name> folder, names "vert.spv", "frag.spv", main as "vert()", "frag()" ?
    std::filesystem::path vertex;
    std::string vertexMain;
    std::filesystem::path fragment;
    std::string fragmentMain;
    std::vector<BindingType> bindings;
};

} // namespace galaxias
