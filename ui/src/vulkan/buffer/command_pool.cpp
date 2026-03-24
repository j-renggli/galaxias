#include "command_pool.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

CommandPool::CommandPool(const Device& device)
    : device_{device.device()}
{
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = device.graphicsFamilyQueue();

    ensure(vkCreateCommandPool(device_, &poolInfo, nullptr, &pool_), "Create graphics command pool");
}

CommandPool::~CommandPool() { vkDestroyCommandPool(device_, pool_, nullptr); }

} // namespace galaxias
