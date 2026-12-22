#pragma once

#include "buffer.h"

#include <memory>

namespace galaxias
{

class CommandBuffer;
class DataTransferCommand;

class IndexBuffer : public Buffer
{
public:
    IndexBuffer() = delete;
    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer(IndexBuffer&&) noexcept = default;
    ~IndexBuffer() override {}

    IndexBuffer& operator=(const IndexBuffer&) = delete;
    IndexBuffer& operator=(IndexBuffer&&) noexcept = delete;

    template <class T>
    static std::shared_ptr<IndexBuffer> create(const Device& device, DataTransferCommand& transfer, const T& container)
    {
        constexpr bool is16 = std::is_same_v<typename T::value_type, uint16_t>;
        constexpr bool is32 = std::is_same_v<typename T::value_type, uint32_t>;
        static_assert(is16 || is32, "Must be either uint16_t or uint32_t based");
        const VkDeviceSize bufferSize = sizeof(typename T::value_type) * container.size();
        return createFromSpan(device,
                              transfer,
                              std::span<const int8_t>{reinterpret_cast<const int8_t*>(container.data()), bufferSize},
                              container.size(),
                              is16 ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32);
    }

    void bind(const Device& device, VkCommandBuffer buffer);
    size_t count() const { return count_; }

private:
    IndexBuffer(const Device& device, VkDeviceSize bufferSize, size_t count, VkIndexType type);

    static std::shared_ptr<IndexBuffer> createFromSpan(const Device& device,
                                                       DataTransferCommand& transfer,
                                                       const std::span<const int8_t>& data,
                                                       size_t count,
                                                       VkIndexType type);

    size_t count_;
    VkIndexType type_;
};

} // namespace galaxias
