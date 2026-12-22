#include "descriptor.h"

#include "../device.h"
#include "descriptor_set.h"
#include "descriptor_set_layout.h"

namespace galaxias
{

DescriptorPool::DescriptorPool(const Device& device, size_t uniformCount)
    : device_{device}
{
    const auto& fn = device_.functions();
    VkDescriptorPoolSize descPoolSizes = {.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                          .descriptorCount =
                                              static_cast<uint32_t>(uniformCount)}; // ratio * uniformCount
    VkDescriptorPoolCreateInfo descPoolInfo{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
                                            .pNext = nullptr,
                                            .flags = 0,
                                            .maxSets = static_cast<uint32_t>(2 * uniformCount),
                                            .poolSizeCount = 1,
                                            .pPoolSizes = &descPoolSizes};
    if (fn.vkCreateDescriptorPool(device_.logical(), &descPoolInfo, nullptr, &pool_) != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create descriptor pool");
    }

    // createSet();
}

std::shared_ptr<DescriptorSet> DescriptorPool::createSet(const DescriptorSetLayout& layout)
{
    // TODO: Check layout already exists...
    return std::make_shared<DescriptorSet>(device_, pool_, layout.rawSet());
}

DescriptorPool::~DescriptorPool()
{
    const auto& fn = device_.functions();

    if (pool_)
    {
        fn.vkDestroyDescriptorPool(device_.logical(), pool_, nullptr);
        pool_ = nullptr;
    }
}

} // namespace galaxias
