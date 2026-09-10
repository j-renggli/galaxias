#pragma once

#include <memory>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;
class ISwapChain;
class Shader;

class Pipeline
{
public:
    Pipeline(const Device& device);
    virtual ~Pipeline() {}

    VkPipeline& raw() { return pipeline_; }

protected:
    const Device& device_;
    // const IFunctions& fn_;
    // const VkDevice device_;
    VkPipeline pipeline_;
};

class GraphicsPipeline : public Pipeline
{
public:
    GraphicsPipeline(const Device& device,
                     const Shader& shader,
                     const ISwapChain& swapChain,
                     const VkVertexInputBindingDescription& bindingDescription,
                     const std::array<VkVertexInputAttributeDescription, 2>& attributeDescriptions,
                     const VkDescriptorSetLayout& descriptorSetLayout = nullptr);
    ~GraphicsPipeline();

    VkPipelineLayout layout_;
    //    std::unique_ptr<PipelineLayout> layout_;
    //    const IFunctions& fn_;
    //    const VkDevice device_;
    //        VkPipeline pipeline_;
    //    //  PipelineLayout
    //    //     VkRenderPass renderPass_;
};

} // namespace galaxias
