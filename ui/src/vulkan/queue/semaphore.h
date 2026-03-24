#pragma once

#define VK_NO_PROTOTYPES 1

#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

class Semaphore
{
public:
    Semaphore(const Device& device);

    ~Semaphore();

    VkSemaphore raw() const { return semaphore_; }

private:
    const Device& device_;
    VkSemaphore semaphore_;
};

} // namespace galaxias
