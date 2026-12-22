#include "vertex.h"

#include "../command/buffer.h"
#include "../device.h"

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
VertexBuffer::createFromSpan(const Device& device, DataTransferCommand& transfer, const std::span<const int8_t>& data)
{
    // TODO: Don't upload vertex independently from indices. Instead initialise transfer outside, start upload here,
    // queue multiple uploads...
    std::shared_ptr<VertexBuffer> buffer{new VertexBuffer{device, data.size()}};
    transfer.upload(data, buffer->buffer(), true);

    return buffer;
}

} // namespace galaxias
