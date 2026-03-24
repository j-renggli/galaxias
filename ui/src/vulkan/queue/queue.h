#pragma once

#define VK_NO_PROTOTYPES 1

#include "../device.h"

#include <vulkan/vulkan_core.h>

namespace galaxias
{

class CommandBuffer;
class IFences;
class IFunctions;
class ISwapChain;

class Queue
{
public:
    Queue(const Device& device);

protected:
    VkQueue queue_;
    const Device& device_;
};

// class SubmitQueue : public Queue
//{
// public:
//     SubmitQueue(const Device& device);

//    void submit(const CommandBuffer& command,
//                const IFences& fences,
//                const std::vector<VkSemaphore>& waitSemaphores,
//                const std::vector<VkPipelineStageFlags>& waitStages,
//                const std::vector<VkSemaphore>& signalSemaphores);
//};

class PresentQueue : public Queue
{
public:
    PresentQueue(const Device& device);

    VkResult
    present(const ISwapChain& swapChain, const std::vector<VkSemaphore>& signalSemaphores, uint32_t imageIndex);
};

} // namespace galaxias
