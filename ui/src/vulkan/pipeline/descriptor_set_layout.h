#pragma once

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

class DescriptorSetLayout
{
public:
    DescriptorSetLayout(const Device& device, size_t bindings);
    ~DescriptorSetLayout();

    VkDescriptorSetLayout rawSet() const { return setLayout_; }
    VkPipelineLayout rawPipeline() const { return pipelineLayout_; }
    VkPipelineLayout createPipelineLayout();

private:
    const Device& device_;
    VkDescriptorSetLayout setLayout_;
    VkPipelineLayout pipelineLayout_;
};

} // namespace galaxias
