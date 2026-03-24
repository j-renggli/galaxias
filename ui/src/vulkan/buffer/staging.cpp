#include "staging.h"

#include "../device.h"
#include "../utils.h"

#include <cstring>
#include <stdexcept>

namespace galaxias
{

StagingBuffer::StagingBuffer(const Device& device, VkDeviceSize bufferSize)
    : Buffer{device,
             bufferSize,
             VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
             VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT}
{
}

StagingBuffer::~StagingBuffer() = default;

void StagingBuffer::copyFromHost(const std::span<const int8_t>& buffer)
{
    if (buffer.size() > allocatedSize_)
    {
        throw std::runtime_error("Too much data to copy");
    }

    void* data{nullptr};
    ensure(fn_.vkMapMemory(device_, bufferMemory_, 0, size_, 0, &data), "Map memory");
    std::memcpy(data, buffer.data(), buffer.size());
    fn_.vkUnmapMemory(device_, bufferMemory_);
    size_ = buffer.size();
}

} // namespace galaxias
