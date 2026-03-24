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
    //    VkShaderModuleCreateInfo createInfo{};
    //    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    //    createInfo.codeSize = code.size();
    //    createInfo.pCode = reinterpret_cast<const uint32_t *>(code.data());
    VkShaderModuleCreateInfo createInfo /*_.emplace_back(*/ {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                                                             nullptr,
                                                             static_cast<VkShaderModuleCreateFlags>(0),
                                                             data.bytes(),
                                                             data.data()};

    shaderModules_.resize(shaderModules_.size() + 1);

    //    typedef struct VkShaderModuleCreateInfo {
    //        VkStructureType              sType;
    //        const void*                  pNext;
    //        VkShaderModuleCreateFlags    flags;
    //        size_t                       codeSize;
    //        const uint32_t*              pCode;
    //    } VkShaderModuleCreateInfo;

    //    VkShaderModuleCreateInfo shaderInfo;
    //    memset(&shaderInfo, 0, sizeof(shaderInfo));
    //    shaderInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    //    shaderInfo.codeSize = file.bytes();
    //    shaderInfo.pCode = while.data();
    //    Q_PROPERTY(type name READ name WRITE setName NOTIFY nameChanged)
    //    shaderModules_.resize(createInfo_.size());
    ensure(fn_.vkCreateShaderModule(device_, &createInfo, nullptr, &shaderModules_.back()), "Create shader module");

    //    VkPipelineShaderStageCreateInfo info;
    VkPipelineShaderStageCreateInfo test{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                         nullptr,
                                         static_cast<VkPipelineShaderStageCreateFlags>(0),
                                         flags,
                                         shaderModules_.back(),
                                         name.c_str(),
                                         nullptr};
    stages_.push_back(test);
    //    const auto test2 = test;
    //    stages_.push_back(VkPipelineShaderStageCreateInfo{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
    //                                                      nullptr,
    //                                                      static_cast<VkPipelineShaderStageCreateFlags>(0),
    //                                                      flags,
    //                                                      shaderModules_.back(),
    //                                                      name.c_str(),
    //                                                      nullptr});
}

} // namespace galaxias
