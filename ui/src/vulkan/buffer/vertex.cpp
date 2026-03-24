#include "vertex.h"

#include "../device.h"
#include "command.h"
#include "staging.h"

namespace galaxias
{

VertexBuffer::VertexBuffer(const Device& device, VkDeviceSize bufferSize)
    : Buffer{device,
             bufferSize,
             VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
             VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT}
{
}

std::shared_ptr<VertexBuffer>
VertexBuffer::createFromSpan(const Device& device, CommandBuffer& command, const std::span<const int8_t>& data)
{
    // Staging part
    StagingBuffer staging{device, data.size()};

    staging.copyFromHost(data);

    // Device buffer
    std::shared_ptr<VertexBuffer> buffer{new VertexBuffer{device, data.size()}};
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

} // namespace galaxias
