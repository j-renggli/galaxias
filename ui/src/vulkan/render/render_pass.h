#pragma once

#define VK_NO_PROTOTYPES 1

#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;

class RenderPass
{
public:
    RenderPass(const Device& device, const VkFormat& imageFormat);
    ~RenderPass();

    VkRenderPass& raw() { return renderPass_; }
    const VkRenderPass& raw() const { return renderPass_; }

private:
    const IFunctions& fn_;
    const VkDevice device_;
    VkRenderPass renderPass_;
};

} // namespace galaxias
