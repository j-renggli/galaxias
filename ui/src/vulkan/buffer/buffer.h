#pragma once

#include <span>

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;
class IFunctions;

class Buffer
{
public:
    Buffer() = delete;
    Buffer(const Device& device, VkDeviceSize bufferSize, VkBufferUsageFlags usage, VkMemoryPropertyFlags props);
    Buffer(const Buffer&) = delete;
    Buffer(Buffer&&) noexcept = default;
    virtual ~Buffer();

    Buffer& operator=(const Buffer&) = delete;
    Buffer& operator=(Buffer&&) noexcept = delete;

    VkBuffer buffer() const { return buffer_; }

    VkDeviceSize size() const { return size_; }

public:
    static inline VkDeviceSize bytesAlign(VkDeviceSize rawSize, VkDeviceSize bytes)
    {
        return (rawSize + bytes - 1) & ~(bytes - 1);
    }

protected:
    const IFunctions& fn_;
    VkDevice device_;
    VkDeviceSize size_;
    VkDeviceSize allocatedSize_;
    VkBuffer buffer_;
    VkDeviceMemory bufferMemory_;
};

} // namespace galaxias
