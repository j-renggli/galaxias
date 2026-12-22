#pragma once

#include <functional>
#include <memory>
#include <string>

// #define VK_NO_PROTOTYPES 1

#include <vulkan/vulkan_core.h>

namespace galaxias
{

#define VK_CALLABLE(name)                                                                                              \
    template <class... Params>                                                                                         \
    void name(const Params&... params) const                                                                           \
    {                                                                                                                  \
        static PFN_##name fn = load<PFN_##name>(#name);                                                                \
        fn(params...);                                                                                                 \
    }

#define VK_CALLABLE_WITH_RESULT(name)                                                                                  \
    template <class... Params>                                                                                         \
    [[nodiscard]] VkResult name(const Params&... params) const                                                         \
    {                                                                                                                  \
        static PFN_##name fn = load<PFN_##name>(#name);                                                                \
        return fn(params...);                                                                                          \
    }

#define VK_EXTENSION(name)                                                                                             \
    template <class... Params>                                                                                         \
    void name(const Params&... params) const                                                                           \
    {                                                                                                                  \
        static PFN_##name##KHR fn = load<PFN_##name##KHR>(#name "KHR");                                                \
        return fn(params...);                                                                                          \
    }

#define VK_EXTENSION_WITH_RESULT(name)                                                                                 \
    template <class... Params>                                                                                         \
    [[nodiscard]] VkResult name(const Params&... params) const                                                         \
    {                                                                                                                  \
        static PFN_##name##KHR fn = load<PFN_##name##KHR>(#name "KHR");                                                \
        return fn(params...);                                                                                          \
    }

class IFunctions
{
public:
    virtual ~IFunctions() {}

    template <class T>
    T load(const std::string& name) const
    {
        auto fn = reinterpret_cast<T>(loadFunction(name));
        if (!fn)
        {
            throw std::runtime_error("Missing function " + name);
        }

        return fn;
    }

    //    template <class T, class... Params>
    //    VkResult call(const std::string& name, const Params&... params) const
    //    {
    //        return load<T>(name)(params...);
    //    }

    //    template <class... Params>
    //    VkResult vkGetPhysicalDeviceSurfaceCapabilities(const Params&... params) const
    //    {
    //        return load<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>("vkGetPhysicalDeviceSurfaceCapabilitiesKHR")(
    //            params...);
    //    }
    VK_CALLABLE(vkCmdBeginRenderPass);
    VK_CALLABLE(vkCmdBindIndexBuffer);
    VK_CALLABLE(vkCmdCopyBuffer);
    VK_CALLABLE(vkCmdEndRenderPass);
    VK_CALLABLE(vkCmdSetScissor);
    VK_CALLABLE(vkCmdSetViewport);
    VK_CALLABLE(vkDestroyBuffer);
    VK_CALLABLE(vkDestroyDescriptorPool);
    VK_CALLABLE(vkDestroyDescriptorSetLayout);
    VK_CALLABLE(vkDestroyFence);
    VK_CALLABLE(vkDestroyFramebuffer);
    VK_CALLABLE(vkDestroyImageView);
    VK_CALLABLE(vkDestroyPipeline);
    VK_CALLABLE(vkDestroyPipelineLayout);
    VK_CALLABLE(vkDestroyRenderPass);
    VK_CALLABLE(vkDestroyShaderModule);
    VK_CALLABLE(vkFreeMemory);
    VK_CALLABLE(vkGetDeviceQueue);
    VK_CALLABLE(vkGetPhysicalDeviceProperties);
    VK_CALLABLE(vkGetPhysicalDeviceMemoryProperties);
    VK_CALLABLE(vkGetPhysicalDeviceQueueFamilyProperties);
    VK_CALLABLE(vkGetBufferMemoryRequirements);
    VK_CALLABLE(vkResetCommandBuffer);
    VK_CALLABLE(vkResetFences);
    VK_CALLABLE(vkUnmapMemory);
    VK_CALLABLE(vkUpdateDescriptorSets);

    VK_CALLABLE_WITH_RESULT(vkAllocateCommandBuffers);
    VK_CALLABLE_WITH_RESULT(vkAllocateDescriptorSets);
    VK_CALLABLE_WITH_RESULT(vkAllocateMemory);
    VK_CALLABLE_WITH_RESULT(vkBeginCommandBuffer);
    VK_CALLABLE_WITH_RESULT(vkBindBufferMemory);
    VK_CALLABLE_WITH_RESULT(vkCreateDescriptorPool);
    VK_CALLABLE_WITH_RESULT(vkCreateDescriptorSetLayout);
    VK_CALLABLE_WITH_RESULT(vkCreateFence);
    VK_CALLABLE_WITH_RESULT(vkCreateFramebuffer);
    VK_CALLABLE_WITH_RESULT(vkCreateGraphicsPipelines);
    VK_CALLABLE_WITH_RESULT(vkCreateImageView);
    VK_CALLABLE_WITH_RESULT(vkCreatePipelineLayout);
    VK_CALLABLE_WITH_RESULT(vkCreateRenderPass);
    VK_CALLABLE_WITH_RESULT(vkCreateSemaphore);
    VK_CALLABLE_WITH_RESULT(vkCreateShaderModule);
    VK_CALLABLE_WITH_RESULT(vkEndCommandBuffer);
    VK_CALLABLE_WITH_RESULT(vkMapMemory);
    VK_CALLABLE_WITH_RESULT(vkQueueSubmit);
    VK_CALLABLE_WITH_RESULT(vkQueueWaitIdle);
    VK_CALLABLE_WITH_RESULT(vkWaitForFences);

    // Semaphore
    VK_CALLABLE(vkDestroySemaphore);

    //    //    VK_CALLABLE_WITH_RESULT(vkCreateBuffer)
    VkResult vkCreateBuffer(VkDevice device,
                            const VkBufferCreateInfo* pCreateInfo,
                            const VkAllocationCallbacks* pAllocator,
                            VkBuffer* pBuffer) const
    {
        static PFN_vkCreateBuffer fn = load<PFN_vkCreateBuffer>("vkCreateBuffer");
        return fn(device, pCreateInfo, pAllocator, pBuffer);
    }

    //    VK_FUNCTION(vkEnumerateDeviceExtensionProperties)

    VK_EXTENSION_WITH_RESULT(vkCreateSwapchain);
    VK_EXTENSION_WITH_RESULT(vkGetSwapchainImages);
    VK_EXTENSION(vkDestroySwapchain);
    VK_EXTENSION_WITH_RESULT(vkGetPhysicalDeviceSurfaceCapabilities);
    VK_EXTENSION_WITH_RESULT(vkGetPhysicalDeviceSurfaceFormats);
    VK_EXTENSION_WITH_RESULT(vkGetPhysicalDeviceSurfacePresentModes);
    VK_EXTENSION_WITH_RESULT(vkGetPhysicalDeviceSurfaceSupport);
    VK_EXTENSION_WITH_RESULT(vkQueuePresent);

    //    vkGetPhysicalDeviceSurfaceCapabilitiesKHR

    //    auto vkGetPhysicalDeviceSurfaceCapabilities =
    //        device.functionLoader().load<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>(
    //            "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    //    vkGetPhysicalDeviceSurfaceCapabilities(device.physical(), device.surface(), &details.capabilities);

private:
    virtual PFN_vkVoidFunction loadFunction(const std::string& name) const = 0;
};

template <class T>
class ISimpleWrapper
{
public:
    virtual ~ISimpleWrapper() {}

    virtual T raw() const = 0;
};

class IPhysicalDeviceWrapper
{
public:
    virtual ~IPhysicalDeviceWrapper() {}

    virtual VkPhysicalDevice raw() const = 0;

    virtual uint32_t graphicsFamily() const = 0;
    virtual uint32_t presentFamily() const = 0;
    virtual uint32_t transferFamily() const = 0;
};

class Device
{
public:
    Device() = delete;

    Device(std::unique_ptr<ISimpleWrapper<VkSurfaceKHR>>&& surface,
           std::unique_ptr<IPhysicalDeviceWrapper>&& physical,
           std::unique_ptr<ISimpleWrapper<VkDevice>>&& logical,
           std::unique_ptr<IFunctions>&& functions);

    Device(VkPhysicalDevice physical,
           VkDevice device,
           std::unique_ptr<IFunctions>&& functions,
           VkSurfaceKHR surface,
           VkDeviceSize alignmentBytes);

    Device(const Device&) = delete;
    Device(Device&&) noexcept = delete;

    ~Device();

    Device& operator=(const Device&) = delete;
    Device& operator=(Device&&) noexcept = delete;

    VkSurfaceKHR surface() const { return surface_->raw(); }
    VkPhysicalDevice physical() const { return physical_->raw(); }
    [[deprecated]] VkDevice device() const { return logical_->raw(); }
    VkDevice logical() const { return logical_->raw(); }

    const IFunctions& functions() const { return *functions_; }

    VkDeviceSize alignmentBytes() const { return alignmentBytes_; }

    uint32_t memoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) const;

    enum class FamilyQueue
    {
        Transfer,
        Graphics,
        Present
    };
    uint32_t getFamilyQueue(FamilyQueue family) const;

private:
    const std::unique_ptr<ISimpleWrapper<VkSurfaceKHR>> surface_;
    const std::unique_ptr<IPhysicalDeviceWrapper> physical_;
    const std::unique_ptr<ISimpleWrapper<VkDevice>> logical_;

    std::unique_ptr<IFunctions> functions_;
    VkDeviceSize alignmentBytes_;

    VkPhysicalDeviceMemoryProperties memProperties_;

    //    uint32_t graphicsFamily_;
    //    uint32_t presentFamily_;
};

} // namespace galaxias
