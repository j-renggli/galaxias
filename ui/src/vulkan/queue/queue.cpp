#include "queue.h"

// #include "../buffer/command.h"
// #include "../device.h"
#include "../render/swap_chain.h"
// #include "fence.h"

namespace galaxias
{

Queue::Queue(const Device& device)
    : device_{device}
//    , fn_{fn}
{
}

// SubmitQueue::SubmitQueue(const Device& device)
//     : Queue{device}
//{
//     device_.functions().vkGetDeviceQueue(device.logical(), device.graphicsFamilyQueue(), 0, &queue_);
// }

// void SubmitQueue::submit(const CommandBuffer& command,
//                          const IFences& fences,
//                          const std::vector<VkSemaphore>& waitSemaphores,
//                          const std::vector<VkPipelineStageFlags>& waitStages,
//                          const std::vector<VkSemaphore>& signalSemaphores)
//{
//     VkSubmitInfo submitInfo{};
//     submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

//    if (waitSemaphores.size() != waitStages.size())
//    {
//        throw std::runtime_error("Incompatible wait vectors");
//    }

//    //    VkSemaphore waitSemaphores[] = {imageAvailableSemaphores_->at(currentFrame)};
//    //    VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
//    submitInfo.waitSemaphoreCount = waitSemaphores.size();
//    submitInfo.pWaitSemaphores = waitSemaphores.data();
//    submitInfo.pWaitDstStageMask = waitStages.data();

//    submitInfo.commandBufferCount = 1;
//    submitInfo.pCommandBuffers = &command.current();

//    //    VkSemaphore signalSemaphores[] = {renderFinishedSemaphores_->at(currentFrame)};
//    submitInfo.signalSemaphoreCount = signalSemaphores.size();
//    submitInfo.pSignalSemaphores = signalSemaphores.data();

//    if (device_.functions().vkQueueSubmit(queue_, 1, &submitInfo, fences.active()) != VK_SUCCESS)
//    {
//        throw std::runtime_error("failed to submit draw command buffer!");
//    }
//}

PresentQueue::PresentQueue(const Device& device)
    : Queue{device}
{
    device_.functions().vkGetDeviceQueue(device.logical(), device.presentFamilyQueue(), 0, &queue_);
}

VkResult PresentQueue::present(const ISwapChain& swapChain,
                               const std::vector<VkSemaphore>& signalSemaphores,
                               uint32_t imageIndex)
{
    const auto& swapChainKhr = swapChain.raw();
    if (!swapChainKhr)
    {
        return VK_SUCCESS;
    }

    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    presentInfo.waitSemaphoreCount = signalSemaphores.size();
    presentInfo.pWaitSemaphores = signalSemaphores.data();

    //    VkSwapchainKHR swapChains[] = {swapChainKhr};
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = &swapChainKhr;

    presentInfo.pImageIndices = &imageIndex;

    return device_.functions().vkQueuePresent(queue_, &presentInfo);
}

} // namespace galaxias
