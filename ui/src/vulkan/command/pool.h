#pragma once

#include <vulkan/vulkan_core.h>

#include <memory>
#include <vector>

namespace galaxias
{

class CommandBufferNew;
class DataTransferCommand;
class Device;
class Queue;

class ICommandBuffer
{
public:
    virtual ~ICommandBuffer() {}
};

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

    std::vector<std::shared_ptr<CommandBufferNew>> createCommandBuffers(const Queue& queue, size_t count, bool primary);
    std::vector<std::shared_ptr<DataTransferCommand>>
    createDataTransferBuffers(const Queue& queue, size_t count, bool primary);

private:
    const Device& device_;
    VkCommandPool pool_;
};

} // namespace galaxias
