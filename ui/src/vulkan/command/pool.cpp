#include "pool.h"

#include "../device.h"
#include "../utils.h"
#include "buffer.h"

namespace galaxias
{

namespace
{

template <class T>
std::vector<std::shared_ptr<T>>
createBuffers(VkCommandPool pool, const Device& device, const Queue& queue, size_t count, bool primary)
{
    if (count == 0)
    {
        throw std::runtime_error("Must request at least 1 command buffer from the pool");
    }

    std::vector<VkCommandBuffer> buffers(count);

    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = primary ? VK_COMMAND_BUFFER_LEVEL_PRIMARY : VK_COMMAND_BUFFER_LEVEL_SECONDARY;
    allocInfo.commandPool = pool;
    allocInfo.commandBufferCount = buffers.size();

    const auto& fn = device.functions();
    ensure(fn.vkAllocateCommandBuffers(device.logical(), &allocInfo, buffers.data()), "Allocate command buffers");

    std::vector<std::shared_ptr<T>> cmdBuffers;
    cmdBuffers.reserve(buffers.size());
    for (VkCommandBuffer buf : buffers)
    {
        cmdBuffers.push_back(std::make_shared<T>(device, queue, buf));
    }
    return cmdBuffers;
}

} // namespace

CommandPool::CommandPool(const Device& device)
    : device_{device}
{
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = device.getFamilyQueue(Device::FamilyQueue::Graphics);

    ensure(vkCreateCommandPool(device_.logical(), &poolInfo, nullptr, &pool_), "Create graphics command pool");
}

CommandPool::~CommandPool() { vkDestroyCommandPool(device_.logical(), pool_, nullptr); }

std::vector<std::shared_ptr<CommandBufferNew>>
CommandPool::createCommandBuffers(const Queue& queue, size_t count, bool primary)
{
    return createBuffers<CommandBufferNew>(pool_, device_, queue, count, primary);
}

std::vector<std::shared_ptr<DataTransferCommand>>
CommandPool::createDataTransferBuffers(const Queue& queue, size_t count, bool primary)
{
    return createBuffers<DataTransferCommand>(pool_, device_, queue, count, primary);
}

} // namespace galaxias
