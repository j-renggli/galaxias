#pragma once

#define VK_NO_PROTOTYPES 1

#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

class Fence
{
public:
    Fence(const Device& device);

    ~Fence();

    VkFence raw() const { return fence_; }

    void activate();

    void reset();

private:
    const Device& device_;
    VkFence fence_;
};

} // namespace galaxias
