#include "buffer.h"

#include "../buffer/buffer.h"
#include "../buffer/staging.h"
#include "../device.h"
#include "../queue/fence.h"
#include "../queue/queue.h"
#include "../queue/semaphore.h"
#include "../render/swap_chain.h"
#include "../utils.h"
#include "pool.h"

#include <list>
#include <thread>

namespace galaxias
{

namespace
{

struct Sync
{
    Sync(const Device& device, VkCommandBuffer buf)
        : buffer{buf}
        , renderFinished{device}
        , fence{device}
    {
    }

    VkCommandBuffer buffer;
    //    Semaphore imgAvailable;
    Semaphore renderFinished;
    Fence fence;
};

int i = 0;

} // namespace

CommandBufferNew::CommandBufferNew(const Device& device, const Queue& queue, VkCommandBuffer raw)
    : fn_{device.functions()}
    , raw_{raw}
{
}

CommandBufferNew::~CommandBufferNew() = default;

void CommandBufferNew::startRecording(const ISwapChain& swapChain)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    fn_.vkResetCommandBuffer(raw_, /*VkCommandBufferResetFlagBits*/ 0);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    ensure(fn_.vkBeginCommandBuffer(raw_, &beginInfo), "Begin recording command buffer");

    const auto extent = swapChain.extent();
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = swapChain.renderPass();
    renderPassInfo.framebuffer = swapChain.currentFramebuffer();
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = extent;

    constexpr size_t numClearColors{3};
    VkClearValue clearValues[numClearColors];
    VkClearColorValue clearColor = {{0.0f, 0.0f, 0.0f, 1.0f}};
    clearColor.float32[i] = 0.02f;
    i = (i + 1) % 3;
    VkClearDepthStencilValue clearDS = {1.0f, 0};
    clearValues[0].color = clearColor;
    clearValues[1].depthStencil = clearDS;
    clearValues[2].color = clearColor;

    renderPassInfo.clearValueCount = numClearColors;
    renderPassInfo.pClearValues = clearValues;

    fn_.vkCmdBeginRenderPass(raw_, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(extent.width);
    viewport.height = static_cast<float>(extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    fn_.vkCmdSetViewport(raw_, 0, 1, &viewport);

    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = extent;
    fn_.vkCmdSetScissor(raw_, 0, 1, &scissor);
}

void CommandBufferNew::stopRecording(VkQueue queue,
                                     VkFence fence,
                                     const std::vector<VkSemaphore>& waitForSemaphores,
                                     const std::vector<VkSemaphore>& signalToSemaphores)
{
    fn_.vkCmdEndRenderPass(raw_);
    ensure(fn_.vkEndCommandBuffer(raw_), "End recording command buffer");

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    std::vector<VkPipelineStageFlags> waitStages(waitForSemaphores.size(),
                                                 VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);
    submitInfo.waitSemaphoreCount = waitForSemaphores.size();
    submitInfo.pWaitSemaphores = waitForSemaphores.data();
    submitInfo.pWaitDstStageMask = waitStages.data();

    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &raw_;

    submitInfo.signalSemaphoreCount = signalToSemaphores.size();
    submitInfo.pSignalSemaphores = signalToSemaphores.data();

    if (fn_.vkQueueSubmit(queue, 1, &submitInfo, fence) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to submit draw command buffer!");
    }
}

////////////////////////////////////////////////////////////////

DataTransferCommand::DataTransferCommand(const Device& device, const Queue& queue, VkCommandBuffer raw)
    : device_{device}
    , queue_{queue}
    , raw_{raw}
{
}

DataTransferCommand::~DataTransferCommand() = default;

void DataTransferCommand::upload(const std::span<const int8_t>& data, VkBuffer buffer, bool synchronise) const
{
    // TODO: Synchronise does not belong here, but to the queue !
    // Staging part
    StagingBuffer staging{device_, data.size()};
    staging.copyFromHost(data);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    const auto& fn = device_.functions();
    ensure(fn.vkBeginCommandBuffer(raw_, &beginInfo), "Begin command buffer");

    VkBufferCopy copyRegion{};
    copyRegion.size = data.size();

    fn.vkCmdCopyBuffer(raw_, staging.buffer(), buffer, 1, &copyRegion);

    ensure(fn.vkEndCommandBuffer(raw_), "End command buffer");

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &raw_;

    ensure(fn.vkQueueSubmit(queue_.raw(), 1, &submitInfo, VK_NULL_HANDLE), "Submit queue");

    if (synchronise)
    {
        ensure(fn.vkQueueWaitIdle(queue_.raw()), "Wait for queue");
    }
}

////////////////////////////////////////////////////////////////

struct CommandBuffer::Impl
{
    Impl(const Device& device, size_t bufferCount)
        : device_{device}
        , pool_{device}
    {
        if (bufferCount == 0)
        {
            throw std::runtime_error("Must have at least 1 buffer");
        }

        std::vector<VkCommandBuffer> buffers(bufferCount);

        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = pool_.raw();
        allocInfo.commandBufferCount = bufferCount;

        ensure(device.functions().vkAllocateCommandBuffers(device.logical(), &allocInfo, buffers.data()),
               "Allocate command buffers");
        for (const auto& buffer : buffers)
        {
            sync_.emplace_back(device, buffer);
        }

        device.functions().vkGetDeviceQueue(
            device.device(), device.getFamilyQueue(Device::FamilyQueue::Graphics), 0, &graphicsQueue_);

        current_ = sync_.begin();
    }

    VkCommandBuffer& activateNext()
    {
        if (++current_ == sync_.end())
        {
            current_ = sync_.begin();
        }

        current_->fence.activate();
        current_->fence.reset();

        return current_->buffer;
    }

    const Device& device_;
    CommandPool pool_;
    VkQueue graphicsQueue_;
    using SyncList = std::list<Sync>;
    SyncList sync_;
    SyncList::iterator current_;
};

CommandBuffer::CommandBuffer(const Device& device, size_t bufferCount)
    : impl_{std::make_unique<Impl>(device, bufferCount)}
{
}

CommandBuffer::~CommandBuffer() = default;

const VkCommandBuffer& CommandBuffer::current() const { return impl_->current_->buffer; }

VkCommandBuffer& CommandBuffer::startRecording(const ISwapChain& swapChain)
{
    auto& buffer = impl_->activateNext();
    const auto& fn = impl_->device_.functions();
    fn.vkResetCommandBuffer(buffer, /*VkCommandBufferResetFlagBits*/ 0);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    ensure(fn.vkBeginCommandBuffer(buffer, &beginInfo), "Begin recording command buffer");

    const auto extent = swapChain.extent();
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = swapChain.renderPass();
    renderPassInfo.framebuffer = swapChain.currentFramebuffer();
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = extent;

    VkClearValue clearColor = {{{0.0f, 0.0f, 0.0f, 1.0f}}};
    renderPassInfo.clearValueCount = 1;
    renderPassInfo.pClearValues = &clearColor;

    fn.vkCmdBeginRenderPass(buffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(extent.width);
    viewport.height = static_cast<float>(extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    fn.vkCmdSetViewport(buffer, 0, 1, &viewport);

    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = extent;
    fn.vkCmdSetScissor(buffer, 0, 1, &scissor);

    return buffer;
}

void CommandBuffer::stopRecording(const std::vector<VkSemaphore>& waitSemaphores)
{
    ensure(impl_->device_.functions().vkEndCommandBuffer(impl_->current_->buffer), "End recording command buffer");

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    std::vector<VkPipelineStageFlags> waitStages(waitSemaphores.size(), VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT);
    submitInfo.waitSemaphoreCount = waitSemaphores.size();
    submitInfo.pWaitSemaphores = waitSemaphores.data();
    submitInfo.pWaitDstStageMask = waitStages.data();

    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &impl_->current_->buffer;

    VkSemaphore signalSemaphores[] = {impl_->current_->renderFinished.raw()};
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = signalSemaphores;

    if (impl_->device_.functions().vkQueueSubmit(impl_->graphicsQueue_, 1, &submitInfo, impl_->current_->fence.raw()) !=
        VK_SUCCESS)
    {
        throw std::runtime_error("failed to submit draw command buffer!");
    }
}

void CommandBuffer::submitOnce(const std::function<void(VkCommandBuffer)>& apply, bool synchronise)
{
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    VkCommandBuffer buffer = impl_->current_->buffer;

    const auto& fn = impl_->device_.functions();
    ensure(fn.vkBeginCommandBuffer(buffer, &beginInfo), "Begin command buffer");
    apply(buffer);
    ensure(fn.vkEndCommandBuffer(buffer), "End command buffer");

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &buffer;

    ensure(fn.vkQueueSubmit(impl_->graphicsQueue_, 1, &submitInfo, VK_NULL_HANDLE), "Submit queue");

    if (synchronise)
    {
        ensure(fn.vkQueueWaitIdle(impl_->graphicsQueue_), "Wait for queue");
    }
}

VkSemaphore CommandBuffer::renderFinishedSemaphore() const { return impl_->current_->renderFinished.raw(); }

} // namespace galaxias
