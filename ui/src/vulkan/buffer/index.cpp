#include "index.h"

#include "../command/buffer.h"
#include "../device.h"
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

std::shared_ptr<IndexBuffer> IndexBuffer::createFromSpan(const Device& device,
                                                         DataTransferCommand& transfer,
                                                         const std::span<const int8_t>& data,
                                                         size_t count,
                                                         VkIndexType type)
{
    // TODO: Don't upload vertex independently from indices. Instead initialise transfer outside, start upload here,
    // queue multiple uploads...
    std::shared_ptr<IndexBuffer> buffer{new IndexBuffer{device, data.size(), count, type}};
    transfer.upload(data, buffer->buffer(), true);

    return buffer;
}

void IndexBuffer::bind(const Device& device, VkCommandBuffer buffer)
{
    constexpr VkDeviceSize offset{0};
    device.functions().vkCmdBindIndexBuffer(buffer, buffer_, offset, type_);
}

} // namespace galaxias
