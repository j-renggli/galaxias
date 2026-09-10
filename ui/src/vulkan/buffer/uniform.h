#pragma once

#include "buffer.h"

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

    UniformBuffer(const Device& device, const std::span<const int8_t>& data);

private:
    void* mappedBuffer{nullptr};
};

} // namespace galaxias
