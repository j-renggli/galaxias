#include "uniform.h"

#include "../device.h"
#include "../utils.h"

#include <cstring>

namespace galaxias
{

UniformBuffer::UniformBuffer(const Device& device, const std::span<const int8_t>& buffer)
    : Buffer{device,
             buffer.size(),
             VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
             VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT}
{
    ensure(fn_.vkMapMemory(device_, bufferMemory_, 0, size_, 0, &mappedBuffer), "Map memory");
    std::memcpy(mappedBuffer, buffer.data(), buffer.size());
}

UniformBuffer::~UniformBuffer() { fn_.vkUnmapMemory(device_, bufferMemory_); }

} // namespace galaxias
