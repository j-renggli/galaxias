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

Fence::~Fence() { device_.functions().vkDestroyFence(device_.logical(), fence_, nullptr); }

void Fence::activate()
{
    ensure(device_.functions().vkWaitForFences(device_.logical(), 1, &fence_, VK_TRUE, UINT64_MAX), "Wait for fences");
}

void Fence::reset() { device_.functions().vkResetFences(device_.logical(), 1, &fence_); }

bool Fence::waitFor(std::chrono::nanoseconds timeout)
{
    VkResult result = device_.functions().vkWaitForFences(device_.logical(), 1, &fence_, VK_TRUE, timeout.count());
    switch (result)
    {
    case VK_SUCCESS:
        // Reset for next use
        device_.functions().vkResetFences(device_.logical(), 1, &fence_);
        return true;
    case VK_TIMEOUT:
        return false;
    default:
        throw std::runtime_error("Waiting for fence failed with result " + std::to_string(result));
    }
}

} // namespace galaxias
