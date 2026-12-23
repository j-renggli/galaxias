#pragma once

#include "../command/buffer.h"
#include "../command/pool.h"
#include "../queue/fence.h"
#include "../queue/semaphore.h"

#include <memory>

namespace galaxias
{

class CameraUniforms;
class CommandBufferNew;
class DescriptorPool;
class DescriptorSet;
class ModelUniform;
class Queue;

class Frame
{
public:
    Frame(const Device& device);
    ~Frame();

    void setSwapChain(std::shared_ptr<ISwapChain>&& swapChain);
    const ISwapChain& swapChain() const { return *swapChain_; }

    void startRecording(int width, int height);

    void stopRecording();

    VkCommandBuffer commandBuffer() const { return cmdBuffer_->raw(); }

    void addUniform(float y);

    std::vector<std::shared_ptr<ModelUniform>> uniforms() const { return uniforms_; }

    VkDescriptorBufferInfo cameraBI() const;

public:
    std::vector<std::shared_ptr<DescriptorSet>> descriptors;

private:
    const Device& device_;
    std::unique_ptr<Queue> queue_;
    CommandPool cmdPool_;
    std::shared_ptr<CommandBufferNew> cmdBuffer_;
    Fence renderFence_;

    std::shared_ptr<ISwapChain> swapChain_;

    std::unique_ptr<CameraUniforms> camera_;

    std::vector<std::shared_ptr<ModelUniform>> uniforms_;
};

} // namespace galaxias
