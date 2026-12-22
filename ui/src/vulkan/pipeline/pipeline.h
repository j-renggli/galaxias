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
                     VkPipelineLayout pipelineLayout);
    ~GraphicsPipeline();

};

} // namespace galaxias
