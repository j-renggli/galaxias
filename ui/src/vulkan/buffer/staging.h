#pragma once

#define VK_NO_PROTOTYPES 1

#include "buffer.h"

namespace galaxias
{

class StagingBuffer : public Buffer
{
public:
    StagingBuffer(const Device& device, VkDeviceSize bufferSize);
    ~StagingBuffer() override;

    void copyFromHost(const std::span<const int8_t>& buffer);
    void copyTo(Buffer& dest);
};

} // namespace galaxias
