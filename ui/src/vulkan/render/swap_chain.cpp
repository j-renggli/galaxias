#include "swap_chain.h"

#include <algorithm>

#include "../device.h"
#include "../utils.h"
#include "render_pass.h"

#include <limits>

namespace galaxias
{

namespace
{

VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats)
{
    for (const auto& availableFormat : availableFormats)
    {
        if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&
            availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            return availableFormat;
        }
    }

    return availableFormats[0];
}

VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
    for (const auto& availablePresentMode : availablePresentModes)
    {
        if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
        {
            return availablePresentMode;
        }
    }

    return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, uint32_t width, uint32_t height)
{
    if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
    {
        return capabilities.currentExtent;
    }
    else
    {
        VkExtent2D actualExtent = {static_cast<uint32_t>(width), static_cast<uint32_t>(height)};

        actualExtent.width =
            std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        actualExtent.height =
            std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

        return actualExtent;
    }
}

} // namespace

TempSwapChain::TempSwapChain(const Device& device,
                             const std::array<VkFormat, 2>& imageFormat,
                             const std::function<VkFramebuffer()>& currentFramebuffer,
                             VkExtent2D extent)
    : currentFramebuffer_{currentFramebuffer}
    , extent_{extent}
{
    renderPass_ = std::make_unique<RenderPass>(device, imageFormat);
}

TempSwapChain::~TempSwapChain() = default;

VkFramebuffer TempSwapChain::currentFramebuffer() const { return currentFramebuffer_(); }

VkRenderPass TempSwapChain::renderPass() const { return renderPass_->raw(); }

} // namespace galaxias
