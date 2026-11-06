#pragma once

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

class DescriptorSet
{
public:
    DescriptorSet(const Device& device);

private:
    const Device& device_;
    VkDescriptorSetLayout layout_;
};

} // namespace galaxias
