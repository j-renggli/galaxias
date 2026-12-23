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

    void update(); // TODO: On a command buffer ???

protected:
    UniformBuffer(const Device& device, size_t bufferSize);

private:
    virtual const void* cpuData() const = 0;

private:
    void* mappedBuffer{nullptr};
};

class ModelUniform : public UniformBuffer
{
public:
    ModelUniform(const Device& device);

    math::Mat4<float>& model() { return model_; }

private:
    const void* cpuData() const override;

    alignas(16) math::Mat4<float> model_;
};

class CameraUniforms : public UniformBuffer
{
public:
    CameraUniforms(const Device& device);
    ~CameraUniforms();

    void setProjection(int width, int height);

    // Testing
    void setRot(float r);

private:
    const void* cpuData() const override;

    struct Data;
    std::unique_ptr<Data> data_;
};

} // namespace galaxias
