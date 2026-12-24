#include "descriptor_set_layout.h"

#include "../device.h"

#include <ui/shader_info.h>

#include <sstream>

namespace galaxias
{

namespace
{

std::string hash(const std::vector<BindingType>& bindings)
{
    if (bindings.empty())
    {
        return "";
    }

    std::stringstream ss;
    ss << static_cast<int>(bindings.at(0));

    for (size_t i = 1; i < bindings.size(); ++i)
    {
        ss << "," << static_cast<int>(bindings.at(i));
    }

    return ss.str();
}

VkDescriptorType convert(BindingType type)
{
    switch (type)
    {
    case BindingType::Uniform:
        return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    }

    return VK_DESCRIPTOR_TYPE_MAX_ENUM;
}

} // namespace

std::map<DescriptorSetLayout::Key, DescriptorSetLayout::Val> DescriptorSetLayout::s_existingLayouts;

DescriptorSetLayout::DescriptorSetLayout(const Device& device, const std::vector<BindingType>& types)
    : device_{device}
{
    const auto& fn = device_.functions();
    VkDevice logical = device_.logical();

    std::vector<VkDescriptorSetLayoutBinding> layoutBinding(types.size());

    for (size_t i = 0; i < types.size(); ++i)
    {
        layoutBinding[i] = {.binding = static_cast<uint32_t>(i),
                            .descriptorType = convert(types[i]),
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

void DescriptorSetLayout::clear() { s_existingLayouts.clear(); }

std::shared_ptr<DescriptorSetLayout> DescriptorSetLayout::get(const Device& device,
                                                              const std::vector<BindingType>& types)
{
    const auto key = hash(types);
    auto it = s_existingLayouts.find(key);
    if (it != s_existingLayouts.end())
    {
        return it->second;
    }

    std::shared_ptr<DescriptorSetLayout> dsl(new DescriptorSetLayout(device, types));
    s_existingLayouts[key] = dsl;
    return dsl;
}

} // namespace galaxias
