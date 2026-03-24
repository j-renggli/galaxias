#include "index.h"

#include "../device.h"
#include "command.h"
#include "staging.h"

namespace galaxias
{

IndexBuffer::IndexBuffer(const Device& device, VkDeviceSize bufferSize, size_t count, VkIndexType type)
    : Buffer{device,
             bufferSize,
             VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
             VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT}
    , count_{count}
    , type_{type}
{
}

std::shared_ptr<IndexBuffer> IndexBuffer::createFromSpan(
    const Device& device, CommandBuffer& command, const std::span<const int8_t>& data, size_t count, VkIndexType type)
{
    // Staging part
    StagingBuffer staging{device, data.size()};

    staging.copyFromHost(data);

    // Device buffer
    std::shared_ptr<IndexBuffer> buffer{new IndexBuffer{device, data.size(), count, type}};
    command.submitOnce(
        [&device, &staging, &buffer, size = data.size()](VkCommandBuffer commandBuffer)
        {
            VkBufferCopy copyRegion{};
            copyRegion.size = size;
            device.functions().vkCmdCopyBuffer(commandBuffer, staging.buffer(), buffer->buffer(), 1, &copyRegion);
        },
        true);

    return buffer;
}

void IndexBuffer::bind(const Device& device, const CommandBuffer& buffer)
{
    constexpr VkDeviceSize offset{0};
    device.functions().vkCmdBindIndexBuffer(buffer.current(), buffer_, offset, type_);
}

} // namespace galaxias
