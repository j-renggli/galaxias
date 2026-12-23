#include "uniform.h"

#include "../../ui/matrix.h"
#include "../device.h"
#include "../utils.h"

#include <cmath>
#include <cstring>

namespace galaxias
{

UniformBuffer::UniformBuffer(const Device& device, size_t bufferSize)
    : Buffer{device,
             bufferSize,
             VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
             VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT}
{
    ensure(fn_.vkMapMemory(device_, bufferMemory_, 0, size_, 0, &mappedBuffer), "Map memory");
}

UniformBuffer::~UniformBuffer() { fn_.vkUnmapMemory(device_, bufferMemory_); }

void UniformBuffer::update() { std::memcpy(mappedBuffer, cpuData(), size_); }

ModelUniform::ModelUniform(const Device& device)
    : UniformBuffer(device, sizeof(float) * 16 * 1)
    , model_{math::Mat4<float>::Identity()}
{
    model_(0, 0) = 0.6f;
    model_(1, 1) = 0.7f;
    model_(2, 2) = 0.5f;
    model_(1, 3) = 1.5f;
}

const void* ModelUniform::cpuData() const { return model_.data(); }

struct CameraUniforms::Data
{
    alignas(16) math::Mat4<float> view_;
    alignas(16) math::Mat4<float> proj_;
};

CameraUniforms::CameraUniforms(const Device& device)
    : UniformBuffer(device, sizeof(float) * 16 * 2)
    , data_{std::make_unique<Data>(
          math::makeVulkanLookAtMatrix<float>({5.0f, -10.0f, 2.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}),
          math::makeVulkanPerspectiveMatrix<float>(M_PI / 4.f, 1.f, 0.01f, 100.f))}
{
}

const void* CameraUniforms::cpuData() const { return data_.get(); }

CameraUniforms::~CameraUniforms() = default;

void CameraUniforms::setProjection(int width, int height)
{
    data_->proj_ = math::makeVulkanPerspectiveMatrix<float>(M_PI / 4.f, width / height, 0.01f, 100.f);
}

void CameraUniforms::setRot(float r)
{
    constexpr float mult = -3.f;
    const float x = mult * sin(r);
    const float y = mult * cos(r) * sin(r / 5.f);
    const float z = mult * cos(r / 5.f);
    data_->view_ = math::makeVulkanLookAtMatrix<float>({x, y, z}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f});
}

} // namespace galaxias
