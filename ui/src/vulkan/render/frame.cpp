#include "frame.h"

#include "../buffer/uniform.h"
#include "../device.h"
#include "../pipeline/descriptor.h"
#include "../pipeline/descriptor_set.h"
#include "../queue/queue.h"

#include <thread>

namespace galaxias
{

Frame::Frame(const Device& device)
    : device_{device}
    , queue_{std::make_unique<GraphicsQueue>(device)}
    , cmdPool_{device}
    , renderFence_{device}
{
    cmdBuffer_ = cmdPool_.createCommandBuffers(*queue_, 1, true).at(0);

    camera_ = std::make_unique<CameraUniforms>(device);
}

Frame::~Frame() = default;

void Frame::setSwapChain(std::shared_ptr<ISwapChain>&& swapChain) { swapChain_ = std::move(swapChain); }

void Frame::addUniform(float y)
{
    uniforms_.push_back(std::make_unique<ModelUniform>(device_));
    uniforms_.back()->model()(1, 3) = y;
}

VkDescriptorBufferInfo Frame::cameraBI() const
{
    return VkDescriptorBufferInfo{.buffer = camera_->buffer(), .offset = 0, .range = camera_->size()};
}

void Frame::startRecording(int width, int height)
{
    camera_->setProjection(width, height);
    static float rot = 1e-3f;
    camera_->setRot(rot);
    rot += 1e-3f;
    camera_->update();

    if (!renderFence_.waitFor(std::chrono::seconds(1)))
    {
        throw std::runtime_error("Could not start recording next frame");
    }

    cmdBuffer_->startRecording(*swapChain_);
}

void Frame::stopRecording()
{
    std::vector<VkSemaphore> waitFor;
    std::vector<VkSemaphore> signalTo; // = {renderSemaphore_.raw()};
    cmdBuffer_->stopRecording(queue_->raw(), renderFence_.raw(), waitFor, signalTo);

    // Trick to slow down changes
    // std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

} // namespace galaxias
