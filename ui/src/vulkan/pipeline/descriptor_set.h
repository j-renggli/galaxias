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
    DescriptorSet(const Device& device, VkDescriptorPool pool, VkDescriptorSetLayout layout);
    ~DescriptorSet();

    VkDescriptorSet set() const { return set_; }

private:
    const Device& device_;
    VkDescriptorSet set_;
};

} // namespace galaxias
