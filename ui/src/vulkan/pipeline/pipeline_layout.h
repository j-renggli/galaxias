// #pragma once

// #define VK_NO_PROTOTYPES 1

// #include <vulkan/vulkan_core.h>

// namespace galaxias
//{

// class Device;
// class IFunctions;
//// class RenderPass;

// class PipelineLayout
//{
// public:
//     PipelineLayout(const Device& device);
//     ~PipelineLayout();
//     //    struct Support
//     //    {
//     //        VkSurfaceCapabilitiesKHR capabilities;
//     //        std::vector<VkSurfaceFormatKHR> formats;
//     //        std::vector<VkPresentModeKHR> presentModes;
//     //    };

//    //    SwapChain(const Device& device, uint32_t width, uint32_t height);
//    //    ~SwapChain();

//    //    void createImageViews();

//    //    void createFramebuffers();

//    //    void cleanup();

//    //    operator VkSwapchainKHR&() { return swapChain_; } // TODO DELETE
//    //    VkExtent2D& extent() { return extent_; }
//    //    std::vector<VkFramebuffer>& framebuffers() { return framebuffers_; }
//    //    VkRenderPass& renderPass();

//    //    static Support query(const IFunctions& fn, VkPhysicalDevice device,
//    //    VkSurfaceKHR surface);

// private:
//     VkPipelineLayout layout_;
//     const IFunctions& fn_;
//     VkDevice device_;
//     //     VkSwapchainKHR swapChain_;
//     //     VkExtent2D extent_;
//     //     VkFormat imageFormat_;
//     //     std::vector<VkImage> images_;
//     //     std::vector<VkImageView> imageViews_;
//     //     std::vector<VkFramebuffer> framebuffers_;
//     //     std::unique_ptr<RenderPass> renderPass_;
// };

//} // namespace galaxias
