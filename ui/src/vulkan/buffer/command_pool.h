#pragma once

#include <vulkan/vulkan_core.h>

namespace galaxias
{

class Device;

class CommandPool
{
public:
    CommandPool() = delete;
    CommandPool(const Device& device);
    CommandPool(const CommandPool&) = delete;
    CommandPool(CommandPool&&) noexcept = default;
    ~CommandPool();

    CommandPool& operator=(const CommandPool&) = delete;
    CommandPool& operator=(CommandPool&&) noexcept = default;

    VkCommandPool raw() const { return pool_; }

private:
    VkDevice device_;
    VkCommandPool pool_;
};

} // namespace galaxias
