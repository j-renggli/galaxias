#pragma once

#include <functional>
#include <memory>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class ISwapChain;

class CommandBuffer
{
public:
    CommandBuffer() = delete;
    CommandBuffer(const Device& device, size_t bufferCount = 1);
    CommandBuffer(const CommandBuffer&) = delete;
    CommandBuffer(CommandBuffer&&) noexcept = default;
    virtual ~CommandBuffer();

    CommandBuffer& operator=(const CommandBuffer&) = delete;
    CommandBuffer& operator=(CommandBuffer&&) noexcept = default;

    void submitOnce(const std::function<void(VkCommandBuffer)>& fn, bool synchronise);

    // Deprecated
    const VkCommandBuffer& current() const; //{ return buffers_[current_]; }
    //    // Deprecated
    //    VkCommandBuffer& current() { return buffers_[current_]; }
    //    VkCommandBuffer& next();

    //    VkQueue graphicsQueue() const { return graphicsQueue_; };

    VkCommandBuffer& startRecording(const ISwapChain& swapChain);
    void stopRecording(const std::vector<VkSemaphore>& waitSemaphores);

    VkSemaphore renderFinishedSemaphore() const;

public:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    //    CommandPool pool_;
    //    VkQueue graphicsQueue_;
    //    std::vector<VkCommandBuffer> buffers_;
    //    size_t current_;
    //    imageAvailableSemaphores_ = std::make_unique<Semaphore<2>>(*device_);
    //    renderFinishedSemaphores_ = std::make_unique<Semaphore<2>>(*device_);
    //    inFlightFences_ = std::make_unique<Fence<2>>(*device_);
};

} // namespace galaxias
