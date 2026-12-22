#pragma once

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif
#include "../device.h"
#undef VK_NO_PROTOTYPES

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
    Queue(const Device& device, Device::FamilyQueue family);

    VkQueue raw() const { return queue_; }

protected:
    VkQueue queue_;
};

class TransferQueue : public Queue
{
public:
    TransferQueue(const Device& device);
};

class GraphicsQueue : public Queue
{
public:
    GraphicsQueue(const Device& device);
};

} // namespace galaxias
