#include "descriptor_set_layout.h"

#include "../device.h"

namespace galaxias
{

DescriptorSetLayout::DescriptorSetLayout(const Device& device, size_t bindings)
    : device_{device}
{
    const auto& fn = device_.functions();
    VkDevice logical = device_.logical();

    std::vector<VkDescriptorSetLayoutBinding> layoutBinding(bindings);

    for (size_t i = 0; i < bindings; ++i)
    {
        layoutBinding[i] = {.binding = static_cast<uint32_t>(i),
                            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                            .descriptorCount = 1,
                            .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                            .pImmutableSamplers = nullptr};
    }

    VkDescriptorSetLayoutCreateInfo descLayoutInfo = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
                                                      .pNext = nullptr,
                                                      .flags = 0,
                                                      .bindingCount = static_cast<uint32_t>(layoutBinding.size()),
                                                      .pBindings = layoutBinding.data()};
    if (fn.vkCreateDescriptorSetLayout(logical, &descLayoutInfo, nullptr, &setLayout_) != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create descriptor set layout");
    }

    // Pipeline layout
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 1;
    pipelineLayoutInfo.pSetLayouts = &setLayout_;
    pipelineLayoutInfo.pushConstantRangeCount = 0;

    if (fn.vkCreatePipelineLayout(logical, &pipelineLayoutInfo, nullptr, &pipelineLayout_) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create pipeline layout!");
    }
}

DescriptorSetLayout::~DescriptorSetLayout()
{
    auto& fn = device_.functions();
    fn.vkDestroyPipelineLayout(device_.logical(), pipelineLayout_, nullptr);
    fn.vkDestroyDescriptorSetLayout(device_.logical(), setLayout_, nullptr);
}

} // namespace galaxias
