#pragma once

#include <chrono>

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

    [[deprecated]] void activate();

    [[deprecated]] void reset();

    /// Wait for the fence to be activated and reset it
    bool waitFor(std::chrono::nanoseconds timeout);

private:
    const Device& device_;
    VkFence fence_;
};

} // namespace galaxias
