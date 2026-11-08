#include "uniform.h"

#include "../../ui/matrix.h"
#include "../device.h"
#include "../utils.h"

#include <cmath>
#include <cstring>

namespace galaxias
{

UniformBuffer::UniformBuffer(const Device& device, const std::span<const int8_t>& buffer)
    : UniformBuffer{device, buffer.size()}
{
    update(reinterpret_cast<const void*>(buffer.data()));
}

UniformBuffer::UniformBuffer(const Device& device, size_t bufferSize)
    : Buffer{device,
             bufferSize,
             VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
             VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT}
{
    ensure(fn_.vkMapMemory(device_, bufferMemory_, 0, size_, 0, &mappedBuffer), "Map memory");
}

UniformBuffer::~UniformBuffer() { fn_.vkUnmapMemory(device_, bufferMemory_); }

void UniformBuffer::update(const void* data) { std::memcpy(mappedBuffer, data, size_); }

ModelUniform::ModelUniform(const Device& device)
    : UniformBuffer(device, sizeof(float) * 16 * 1)
    , model_{math::Mat4<float>::Identity()}
{
    update(reinterpret_cast<const void*>(model_.data()));
}

struct VpUniforms::Data
{
    alignas(16) math::Mat4<float> view_;
    alignas(16) math::Mat4<float> proj_;
};

VpUniforms::VpUniforms(const Device& device, float width, float height)
    : UniformBuffer(device, sizeof(float) * 16 * 2)
    , data_{std::make_unique<Data>(
          math::makeVulkanLookAtMatrix<float>({5.0f, -10.0f, 2.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}),
          math::makeVulkanPerspectiveMatrix<float>(M_PI / 4.f, width / height, 0.01f, 100.f))}
{
    update(reinterpret_cast<const void*>(data_.get()));
}

VpUniforms::~VpUniforms() = default;

void VpUniforms::setRot(float r)
{
    constexpr float mult = -3.f;
    const float x = mult * sin(r);
    const float y = mult * cos(r) * sin(r / 5.f);
    const float z = mult * cos(r / 5.f);
    data_->view_ = math::makeVulkanLookAtMatrix<float>({x, y, z}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f});
    update(reinterpret_cast<const void*>(data_.get()));
}

} // namespace galaxias
