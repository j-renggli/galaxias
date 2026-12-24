#pragma once

#include <map>
#include <memory>
#include <vector>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

enum class BindingType;

class DescriptorSetLayout
{
public:
    DescriptorSetLayout() = delete;
    ~DescriptorSetLayout();

    VkDescriptorSetLayout rawSet() const { return setLayout_; }
    VkPipelineLayout rawPipeline() const { return pipelineLayout_; }

    static std::shared_ptr<DescriptorSetLayout> get(const Device& device, const std::vector<BindingType>& types);
    static void clear();

private:
    DescriptorSetLayout(const Device& device, const std::vector<BindingType>& types);

    const Device& device_;
    VkDescriptorSetLayout setLayout_;
    VkPipelineLayout pipelineLayout_;

    using Key = std::string;
    using Val = std::shared_ptr<DescriptorSetLayout>;
    static std::map<Key, Val> s_existingLayouts;
};

} // namespace galaxias
