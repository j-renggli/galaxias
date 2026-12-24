#include "shader.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

Shader::Shader(const Device& device)
    : fn_{device.functions()}
    , device_{device.logical()}
{
}

Shader::~Shader()
{
    for (const auto& module : shaderModules_)
    {
        fn_.vkDestroyShaderModule(device_, module, nullptr);
    }
    shaderModules_.clear();
    stages_.clear();
}

void Shader::addShader(const ShaderData& data, VkShaderStageFlagBits flags, const std::string& name)
{
    VkShaderModuleCreateInfo createInfo{.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                                        .pNext = nullptr,
                                        .flags = static_cast<VkShaderModuleCreateFlags>(0),
                                        .codeSize = data.bytes(),
                                        .pCode = data.data()};

    shaderModules_.resize(shaderModules_.size() + 1);

    ensure(fn_.vkCreateShaderModule(device_, &createInfo, nullptr, &shaderModules_.back()), "Create shader module");

    entryPoints_.push_back(name);

    VkPipelineShaderStageCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                         nullptr,
                                         static_cast<VkPipelineShaderStageCreateFlags>(0),
                                         flags,
                                         shaderModules_.back(),
                                         entryPoints_.back().c_str(),
                                         nullptr};
    stages_.push_back(info);
}

} // namespace galaxias
