#pragma once

#include "buffer.h"
#include <ui/linalg.h>

#include <memory>

namespace galaxias
{

class CommandBuffer;

class UniformBuffer : public Buffer
{
public:
    UniformBuffer() = delete;
    UniformBuffer(const UniformBuffer&) = delete;
    UniformBuffer(UniformBuffer&&) noexcept = default;
    ~UniformBuffer() override;

    UniformBuffer& operator=(const UniformBuffer&) = delete;
    UniformBuffer& operator=(UniformBuffer&&) noexcept = delete;

    template <class T>
    UniformBuffer(const Device& device, const T& container)
        : UniformBuffer{device,
                        std::span<const int8_t>{reinterpret_cast<const int8_t*>(container.data()),
                                                sizeof(typename T::value_type) * container.size()}}
    {
    }

protected:
    UniformBuffer(const Device& device, size_t bufferSize);
    UniformBuffer(const Device& device, const std::span<const int8_t>& data);

    void update(const void* data);

private:
    void* mappedBuffer{nullptr};
};

class ModelUniform : public UniformBuffer
{
public:
    ModelUniform(const Device& device);

private:
    alignas(16) math::Mat4<float> model_;
};

class VpUniforms : public UniformBuffer
{
public:
    VpUniforms(const Device& device, float viewWidth, float viewHeight);
    ~VpUniforms();

    // Testing
    void setRot(float r);

private:
    struct Data;
    std::unique_ptr<Data> data_;
};

} // namespace galaxias
