#pragma once

#include <memory>
#include <vector>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class DescriptorSetLayout;
class Device;
class ISwapChain;
class Shader;
class ShaderInfo;

class GraphicsPipeline
{
public:
    GraphicsPipeline(const Device& device,
                     std::shared_ptr<Shader>&& shader,
                     const std::shared_ptr<DescriptorSetLayout>& descriptorSetLayout);
    ~GraphicsPipeline();

    static std::vector<GraphicsPipeline> create(const Device& device, const std::vector<ShaderInfo>& shaders);

    void initialise(const ISwapChain& swapChain,
                    const VkVertexInputBindingDescription& bindingDescription,
                    const std::vector<VkVertexInputAttributeDescription>& attributeDescriptions);

    const DescriptorSetLayout& descriptorSetLayout() const { return *descriptorSetLayout_; }
    VkPipeline& raw() { return pipeline_; }

private:
    const Device& device_;

    std::shared_ptr<DescriptorSetLayout> descriptorSetLayout_;
    std::shared_ptr<Shader> shader_;
    VkPipeline pipeline_;
};

} // namespace galaxias
