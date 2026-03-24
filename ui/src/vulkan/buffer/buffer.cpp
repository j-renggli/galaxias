#include "buffer.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

Buffer::Buffer(const Device& device, VkDeviceSize bufferSize, VkBufferUsageFlags usage, VkMemoryPropertyFlags props)
    : fn_{device.functions()}
    , device_{device.logical()}
    , size_{bufferSize}
    , allocatedSize_{bytesAlign(bufferSize, device.alignmentBytes())}
    , buffer_{nullptr}
{
    VkBufferCreateInfo bufferInfo = {}; // Zeroed out, important!
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = allocatedSize_;
    bufferInfo.usage = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    ensure(device.functions().vkCreateBuffer(device_, &bufferInfo, nullptr, &buffer_), "Create buffer");

    VkMemoryRequirements memRequirements;
    fn_.vkGetBufferMemoryRequirements(device_, buffer_, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = device.memoryType(memRequirements.memoryTypeBits, props);

    if (fn_.vkAllocateMemory(device_, &allocInfo, nullptr, &bufferMemory_) != VK_SUCCESS)
    {
        fn_.vkDestroyBuffer(device_, buffer_, nullptr);
        throw std::runtime_error("failed to allocate buffer memory!");
    }

    ensure(fn_.vkBindBufferMemory(device_, buffer_, bufferMemory_, 0), "Bind buffer memory");
}

Buffer::~Buffer()
{
    fn_.vkDestroyBuffer(device_, buffer_, nullptr);
    fn_.vkFreeMemory(device_, bufferMemory_, nullptr);
}

} // namespace galaxias
