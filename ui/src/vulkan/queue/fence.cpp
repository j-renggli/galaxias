#include "fence.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

Fence::Fence(const Device& device)
    : device_{device}
{
    static VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    ensure(device_.functions().vkCreateFence(device_.logical(), &fenceInfo, nullptr, &fence_), "Create fence");
}

Fence::~Fence() { device_.functions().vkDestroyFence(device_.device(), fence_, nullptr); }

void Fence::activate()
{
    ensure(device_.functions().vkWaitForFences(device_.logical(), 1, &fence_, VK_TRUE, UINT64_MAX), "Wait for fences");
}

void Fence::reset() { device_.functions().vkResetFences(device_.logical(), 1, &fence_); }

} // namespace galaxias
