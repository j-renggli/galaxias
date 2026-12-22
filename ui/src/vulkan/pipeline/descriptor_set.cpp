#include "descriptor_set.h"

#include "../device.h"

namespace galaxias
{

DescriptorSet::DescriptorSet(const Device& device, VkDescriptorPool pool, VkDescriptorSetLayout layout)
    : device_{device}
{
    VkDescriptorSetAllocateInfo allocInfo = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                             .pNext = nullptr,
                                             // using the pool we just set
                                             .descriptorPool = pool,
                                             // only 1 descriptor
                                             .descriptorSetCount = 1,
                                             // using the global data layout
                                             .pSetLayouts = &layout};

    if (device.functions().vkAllocateDescriptorSets(device_.logical(), &allocInfo, &set_) != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create descriptor set");
    }
}

DescriptorSet::~DescriptorSet()
{
}

} // namespace galaxias
