#include "queue.h"

// #include "../buffer/command.h"
// #include "../device.h"
#include "../render/swap_chain.h"
// #include "fence.h"

namespace galaxias
{

Queue::Queue(const Device& device, Device::FamilyQueue family)
{
    device.functions().vkGetDeviceQueue(device.logical(), device.getFamilyQueue(family), 0, &queue_);
}

TransferQueue::TransferQueue(const Device& device)
    : Queue{device, Device::FamilyQueue::Transfer}
{
}

GraphicsQueue::GraphicsQueue(const Device& device)
    : Queue{device, Device::FamilyQueue::Graphics}
{
}

} // namespace galaxias
