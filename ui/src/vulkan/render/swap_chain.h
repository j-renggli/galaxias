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
                  VkFormat imageFormat,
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

class SwapChain : public ISwapChain
{
public:
    struct Support
    {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    SwapChain(const Device& device, uint32_t width, uint32_t height);
    ~SwapChain();

    void createImageViews();

    void createFramebuffers();

    void cleanup();

    //    operator VkSwapchainKHR&() { return swapChain_; } // TODO DELETE

    VkExtent2D extent() const override { return extent_; }
    VkFramebuffer currentFramebuffer() const override;

    VkRenderPass renderPass() const override;

    void setImageIndex(uint32_t imageIndex);

    static Support query(const IFunctions& fn, VkPhysicalDevice device, VkSurfaceKHR surface);

    VkSwapchainKHR raw() const override { return swapChain_; }

private:
    const IFunctions& fn_;
    VkDevice device_;
    VkSwapchainKHR swapChain_;
    VkExtent2D extent_;
    VkFormat imageFormat_;
    std::vector<VkImage> images_;
    std::vector<VkImageView> imageViews_;
    std::vector<VkFramebuffer> framebuffers_;
    std::unique_ptr<RenderPass> renderPass_;
    uint32_t imageIndex_{0};
};

} // namespace galaxias
