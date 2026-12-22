#include "render_pass.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

RenderPass::RenderPass(const Device& device, const std::array<VkFormat, 2>& imageFormats)
    : fn_{device.functions()}
    , device_{device.logical()}
{
    std::array<VkAttachmentDescription, 3> colorAttachments;
    for (size_t i = 0; i < colorAttachments.size(); ++i)
    {
        auto& colorAttachment = colorAttachments.at(i);

        colorAttachment = VkAttachmentDescription{};
        colorAttachment.format = imageFormats[0];
        colorAttachment.samples = VK_SAMPLE_COUNT_8_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    }
    colorAttachments.at(1).format = imageFormats.at(1);

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentReference depthStencilAttachmentRef{};
    depthStencilAttachmentRef.attachment = 1;
    depthStencilAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorAttachmentRef;
    subpass.pDepthStencilAttachment = &depthStencilAttachmentRef;


    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = colorAttachments.size();
    renderPassInfo.pAttachments = colorAttachments.data();
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;

    ensure(fn_.vkCreateRenderPass(device_, &renderPassInfo, nullptr, &renderPass_), "Create render pass");
}

RenderPass::~RenderPass() { fn_.vkDestroyRenderPass(device_, renderPass_, nullptr); }

} // namespace galaxias
