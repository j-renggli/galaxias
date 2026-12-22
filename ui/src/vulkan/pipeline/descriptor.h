#pragma once

#include <map>
#include <memory>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class DescriptorSet;
class DescriptorSetLayout;
class Device;
class UniformBuffer;

class Descriptor
{
public:
    Descriptor(const UniformBuffer& uniform, const Device& device);

private:
};

class DescriptorPool
{
public:
    DescriptorPool(const Device& device, size_t poolSize);
    ~DescriptorPool();

    // VkDescriptorPool& raw() { return pool_; }

    std::shared_ptr<DescriptorSet> createSet(const DescriptorSetLayout& layout);

    // VkDescriptorSetLayout layout(size_t bindings); // { return layouts_.at(bindings); }

private:
    const Device& device_;
    VkDescriptorPool pool_;
};

} // namespace galaxias
