#pragma once

#include "buffer.h"

#include <memory>

namespace galaxias
{

class DataTransferCommand;

class VertexBuffer : public Buffer
{
public:
    VertexBuffer() = delete;
    VertexBuffer(const VertexBuffer&) = delete;
    VertexBuffer(VertexBuffer&&) noexcept = default;
    ~VertexBuffer() override {}

    VertexBuffer& operator=(const VertexBuffer&) = delete;
    VertexBuffer& operator=(VertexBuffer&&) noexcept = delete;

    template <class T>
    static std::shared_ptr<VertexBuffer> create(const Device& device, DataTransferCommand& transfer, const T& container)
    {
        const VkDeviceSize bufferSize = sizeof(typename T::value_type) * container.size();
        return createFromSpan(
            device, transfer, std::span<const int8_t>{reinterpret_cast<const int8_t*>(container.data()), bufferSize});
    }

private:
    VertexBuffer(const Device& device, VkDeviceSize bufferSize);

    static std::shared_ptr<VertexBuffer>
    createFromSpan(const Device& device, DataTransferCommand& transfer, const std::span<const int8_t>& data);
};

} // namespace galaxias
