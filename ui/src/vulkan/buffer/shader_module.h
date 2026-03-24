#pragma once

#include <core/array.h>

#include <array>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;

class ShaderModule
{
public:
    ShaderModule(const Device& device,
                 const Array<uint32_t, 1, MemType::Host>& vertexShader,
                 const Array<uint32_t, 1, MemType::Host>& fragmentShader);
    ~ShaderModule();

    const VkPipelineShaderStageCreateInfo* stages() const { return stages_.data(); }
    size_t size() { return stages_.size(); }

    //    const VkVertexInputAttributeDescription*

private:
    const IFunctions& fn_;
    VkDevice device_;

    VkShaderModule vertex_;
    VkShaderModule fragment_;
    std::array<VkPipelineShaderStageCreateInfo, 2> stages_;
};

} // namespace galaxias
