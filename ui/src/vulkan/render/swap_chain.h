#pragma once

#include <functional>
#include <memory>
#include <vector>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;
class RenderPass;

class ISwapChain
{
public:
    virtual ~ISwapChain() {}

    virtual VkFramebuffer currentFramebuffer() const = 0;
    virtual VkExtent2D extent() const = 0;
    virtual VkRenderPass renderPass() const = 0;

    virtual VkSwapchainKHR raw() const = 0;
};

class TempSwapChain : public ISwapChain
{
public:
    TempSwapChain(const Device& device,
                  const std::array<VkFormat, 2>& imageFormat,
                  const std::function<VkFramebuffer()>& currentFramebuffer,
                  VkExtent2D extent);
    ~TempSwapChain();

    VkFramebuffer currentFramebuffer() const override;
    VkExtent2D extent() const override { return extent_; }
    VkRenderPass renderPass() const override;

    VkSwapchainKHR raw() const override { return nullptr; }

private:
    std::unique_ptr<RenderPass> renderPass_;
    std::function<VkFramebuffer()> currentFramebuffer_;

    VkExtent2D extent_;
};

} // namespace galaxias
