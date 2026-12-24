#pragma once

#include <core/array.h>

#include <list>
#include <string>
#include <vector>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;

class Shader
{
public:
    Shader(const Device& device);
    ~Shader();

    using ShaderData = View1DArray<uint32_t>;

    void addShader(const ShaderData& data, VkShaderStageFlagBits flags, const std::string& name);

    const std::vector<VkPipelineShaderStageCreateInfo>& stages() const { return stages_; }

private:
    const IFunctions& fn_;
    VkDevice device_;

    std::vector<VkShaderModule> shaderModules_;
    std::vector<VkPipelineShaderStageCreateInfo> stages_;
    std::list<std::string> entryPoints_;
};

} // namespace galaxias
