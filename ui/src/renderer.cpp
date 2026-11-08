#include "renderer.h"

#include "vulkan/buffer/command.h"
#include "vulkan/buffer/index.h"
#include "vulkan/buffer/shader.h"
#include "vulkan/buffer/shader_module.h"
#include "vulkan/buffer/uniform.h"
#include "vulkan/buffer/vertex.h"
#include "vulkan/device.h"
#include "vulkan/pipeline/descriptor_set.h"
#include "vulkan/pipeline/pipeline.h"
#include "vulkan/render/swap_chain.h"
#include "vulkan/utils.h"
#include <core/files.h>
#include <ui/indexed_vertices.h>

#include <QVulkanFunctions>

#include <iostream>
#include <span>
#include <stdexcept>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace galaxias
{

namespace
{

static inline VkDeviceSize realign(VkDeviceSize v, VkDeviceSize byteAlign)
{
    return (v + byteAlign - 1) & ~(byteAlign - 1);
}

class QtFunctionLoader : public IFunctions
{
public:
    QtFunctionLoader(QVulkanInstance& instance)
        : instance_{instance}
    {
    }

private:
    PFN_vkVoidFunction loadFunction(const std::string& name) const override
    {
        return instance_.getInstanceProcAddr(name.c_str());
    }

    QVulkanInstance& instance_;
};

} // namespace

QVulkanWindowRenderer* VulkanWindow::createRenderer()
{
    renderer_ = new Renderer(this);
    return renderer_;
}

void VulkanWindow::addObject(const IIndexedVertices& indexedVertices)
{
    renderer_->createIndexedVertexBuffer(indexedVertices);
}

bool VulkanWindow::waitUntilRunning()
{
    if (!renderer_)
    {
        return false;
    }
    return renderer_->waitUntilRunning();
}

void VulkanWindow::closeEvent(QCloseEvent* event)
{
    std::cout << "Close requested" << std::endl;
    renderer_->requestStop();
    std::cout << "Closing" << std::endl;
    renderer_->cleanup();
    QVulkanWindow::closeEvent(event);
    std::cout << "Closed" << std::endl;
}

////////////////////////////////////////////////////////////////

Renderer::BufferInfo::BufferInfo(VkDeviceSize vertexSize, VkDeviceSize uniformSize, VkDeviceSize alignmentSize)
    : vertexAllocSize{realign(vertexSize, alignmentSize)}
    , uniformAllocSize{realign(uniformSize, alignmentSize)}
{
}

////////////////////////////////////////////////////////////////

Renderer::Renderer(QVulkanWindow* window)
    : window_{window}
    , deviceMemory_{nullptr}
    , buffer_{nullptr}
    , descriptorPool_{nullptr}
    , descriptorSetLayout_{nullptr}
// , pipelineCache_{nullptr}, pipelineLayout_{nullptr} //, pipeline_{nullptr}
{
    const QList<int> counts = window->supportedSampleCounts();
    qDebug() << "Supported sample counts:" << counts;
    for (int s = 16; s >= 4; s /= 2)
    {
        if (counts.contains(s))
        {
            qDebug("Requesting sample count %d", s);
            window->setSampleCount(s);
            break;
        }
    }
}

Renderer::~Renderer() // = default;
{
}

bool Renderer::waitUntilRunning()
{
    std::unique_lock lock{stateMutex_};
    if (currentState_ == State::StopRequested)
    {
        return false;
    }

    stateCV_.wait(lock, [this]() { return currentState_ == State::Running; });
    return true;
}

void Renderer::requestStop()
{
    std::unique_lock lock{stateMutex_};
    if (currentState_ == State::Stopped)
    {
        return;
    }

    currentState_ = State::StopRequested;
    // stateCV_.wait(lock, [this]() { return currentState_ == State::Stopped; });
}

void Renderer::cleanup()
{
    swapChain_ = nullptr;
    graphicsPipeline_ = nullptr;
    buffer_ = nullptr;
    // Uniform buffers
    // descriptorSet_ = nullptr;
    indexedVertexBuffers_.clear();
    // Semaphores
    // Fences
    commandBuffer_ = nullptr;

    physical_ = nullptr;
}

struct SwapChainSupportDetails
{
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

SwapChainSupportDetails querySwapChainSupport(const Device& device) //, VkSurfaceKHR& surface)
{
    SwapChainSupportDetails details;

    //    auto vkGetPhysicalDeviceSurfaceCapabilities =
    //        device.functionLoader().load<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>(
    //            "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    auto two = device.surface();
    ensure(device.functions().vkGetPhysicalDeviceSurfaceCapabilities(device.physical(), two, &details.capabilities),
           "vkGetPhysicalDeviceSurfaceCapabilities");

    uint32_t formatCount{0};
    std::cout << "ASDF" << std::endl;
    //    auto vkGetPhysicalDeviceSurfaceFormats =
    //    device.functions().vkGetPhysicalDeviceSurfaceFormats();
    try
    {
        auto one = device.physical();
        //        std::cout << vkGetPhysicalDeviceSurfaceFormats << std::endl;
        ensure(device.functions().vkGetPhysicalDeviceSurfaceFormats(
                   //                   device.physical(), device.surface(),
                   one,
                   two,
                   &formatCount,
                   nullptr),
               "vkGetPhysicalDeviceSurfaceFormats");
        std::cout << "qwer" << std::endl;
    }
    catch (const std::exception& exc)
    {
        std::cout << exc.what() << std::endl;
        throw;
    }
    std::cout << "uiop" << std::endl;

    std::cout << formatCount << std::endl;
    if (formatCount > 0)
    {
        details.formats.resize(formatCount);
        ensure(device.functions().vkGetPhysicalDeviceSurfaceFormats(
                   device.physical(), device.surface(), &formatCount, details.formats.data()),
               "Get device surface formats");
    }

    return details;
}

bool isDeviceSuitable(const Device& dev) //, VkPhysicalDevice device)
{
    std::cout << "GFQ: " << dev.graphicsFamilyQueue() << std::endl;
    //    QueueFamilyIndices indices = findQueueFamilies(device);

    //    bool extensionsSupported = checkDeviceExtensionSupport(dev.physical());
    //    std::cout << "extensionsSupported: " << extensionsSupported <<
    //    std::endl;

    bool swapChainAdequate = false;
    //    if (extensionsSupported)
    {
        SwapChainSupportDetails swapChainSupport = querySwapChainSupport(dev); //, surface);
        swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
    }
    std::cout << "swapChainAdequate: " << swapChainAdequate << std::endl;

    return /*indices.isComplete() &&*/ /*extensionsSupported &&*/
        swapChainAdequate;
}

void Renderer::initResources()
{
    device_ = window_->device();
    deviceFn_ = window_->vulkanInstance()->deviceFunctions(device_);

    const int concurrentFrameCount = QVulkanWindow::MAX_CONCURRENT_FRAME_COUNT;
    physical_ = std::make_unique<Device>(window_->physicalDevice(),
                                         device_,
                                         std::make_unique<QtFunctionLoader>(*window_->vulkanInstance()),
                                         window_->vulkanInstance()->surfaceForWindow(window_),
                                         window_->physicalDeviceProperties()->limits.minUniformBufferOffsetAlignment);
    commandBuffer_ = std::make_unique<CommandBuffer>(*physical_, concurrentFrameCount);

    //    isDeviceSuitable(*physical_); //, window_->physicalDevice());

    // createPipelineCache();
    // createPipelineLayout();

    initSwapChainResources();

    setupDescriptor();
}

void Renderer::setupDescriptor()
{
    constexpr size_t concurrentFrameCount = QVulkanWindow::MAX_CONCURRENT_FRAME_COUNT;
    VkDescriptorPoolSize descPoolSizes = {.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                          .descriptorCount = concurrentFrameCount * 2};
    VkDescriptorPoolCreateInfo descPoolInfo{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
                                            .pNext = nullptr,
                                            .flags = 0,
                                            .maxSets = concurrentFrameCount * 2,
                                            .poolSizeCount = 1,
                                            .pPoolSizes = &descPoolSizes};
    ensure(deviceFn_->vkCreateDescriptorPool(device_, &descPoolInfo, nullptr, &descriptorPool_),
           "Create descriptor pool");

    VkDescriptorSetLayoutBinding layoutBinding[2];
    layoutBinding[0] = {.binding = 0,
                        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                        .descriptorCount = 1,
                        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                        .pImmutableSamplers = nullptr};
    layoutBinding[1] = {.binding = 1,
                        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                        .descriptorCount = 1,
                        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
                        .pImmutableSamplers = nullptr};
    VkDescriptorSetLayoutCreateInfo descLayoutInfo = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
                                                      .pNext = nullptr,
                                                      .flags = 0,
                                                      .bindingCount = 2,
                                                      .pBindings = layoutBinding};
    ensure(deviceFn_->vkCreateDescriptorSetLayout(device_, &descLayoutInfo, nullptr, &descriptorSetLayout_),
           "Create descriptor set layout");

    // Quick hack to ensure it works
    std::vector<VkDescriptorSetLayout> layouts(concurrentFrameCount, descriptorSetLayout_);
    // allocate one descriptor set for each frame
    VkDescriptorSetAllocateInfo allocInfo = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                             .pNext = nullptr,
                                             // using the pool we just set
                                             .descriptorPool = descriptorPool_,
                                             // only 1 descriptor
                                             .descriptorSetCount = static_cast<uint32_t>(layouts.size()),
                                             // using the global data layout
                                             .pSetLayouts = layouts.data()};

    ensure(deviceFn_->vkAllocateDescriptorSets(device_, &allocInfo, descriptorSet_), "vkAllocateDescriptorSets");

    uniforms_.resize(concurrentFrameCount * 2); // TODO: ...
    for (size_t i = 0; i < concurrentFrameCount; ++i)
    {
        auto& vp = uniforms_.at(2 * i + 0);
        constexpr float h = 100.f;
        constexpr float w = 100.f;
        vp = std::make_shared<VpUniforms>(*physical_, w, h);

        auto& model = uniforms_.at(2 * i + 1);
        model = std::make_shared<ModelUniform>(*physical_);
        VkDescriptorBufferInfo ubi[2];
        ubi[0] = {.buffer = vp->buffer(), .offset = 0, .range = vp->size()};
        ubi[1] = {.buffer = model->buffer(), .offset = 0, .range = model->size()};

        {
            VkWriteDescriptorSet descriptor{.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                            .pNext = nullptr,
                                            .dstSet = descriptorSet_[/*2 **/ i + 0],
                                            .dstBinding = 0, // Matches layout(binding = 0) in shader
                                            .dstArrayElement = 0,
                                            .descriptorCount = 1,
                                            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                            .pImageInfo = nullptr,
                                            .pBufferInfo = &ubi[0],
                                            .pTexelBufferView = nullptr};

            deviceFn_->vkUpdateDescriptorSets(device_, 1, &descriptor, 0, nullptr);
        }
        {
            VkWriteDescriptorSet descriptor{.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                            .pNext = nullptr,
                                            .dstSet = descriptorSet_[i],
                                            .dstBinding = 1, // Matches layout(binding = 1) in shader
                                            .dstArrayElement = 0,
                                            .descriptorCount = 1,
                                            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                            .pImageInfo = nullptr,
                                            .pBufferInfo = &ubi[1],
                                            .pTexelBufferView = nullptr};

            deviceFn_->vkUpdateDescriptorSets(device_, 1, &descriptor, 0, nullptr);
        }
    }
}

// void Renderer::createPipelineCache() {
//   VkPipelineCacheCreateInfo pipelineCacheInfo{
//       .sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
//   ensure(deviceFn_->vkCreatePipelineCache(device_, &pipelineCacheInfo, nullptr,
//                                           &pipelineCache_),
//          "Create pipeline cache");
// }

void Renderer::createIndexedVertexBuffer(const IIndexedVertices& indexedVertices)
{
    try
    {
        std::cout << "Creating" << std::endl;
        indexedVertexBuffers_.push_back(
            std::make_pair(VertexBuffer::create(*physical_, *commandBuffer_, indexedVertices.vertices()),
                           IndexBuffer::create(*physical_, *commandBuffer_, indexedVertices.indices())));
    }
    catch (const std::exception& exc)
    {
        std::cout << exc.what() << std::endl;
        throw;
    }

    Shader shader{*physical_};
    const auto folder = std::filesystem::path{"shaders"};
    shader.addShader(FilesManager::loadFile(folder / "simple_vert.spv"), VK_SHADER_STAGE_VERTEX_BIT, "main");
    shader.addShader(FilesManager::loadFile(folder / "simple_frag.spv"), VK_SHADER_STAGE_FRAGMENT_BIT, "main");

    VkVertexInputBindingDescription bindingDescription{
        .binding = 0, .stride = sizeof(Vertex), .inputRate = VK_VERTEX_INPUT_RATE_VERTEX};

    std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions{
        VkVertexInputAttributeDescription{
            .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(Vertex, pos)},
        VkVertexInputAttributeDescription{
            .location = 1, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(Vertex, col)}};

    graphicsPipeline_ = std::make_unique<GraphicsPipeline>(
        *physical_, shader, *swapChain_, bindingDescription, attributeDescriptions, descriptorSetLayout_);

    return;
}

void Renderer::initSwapChainResources()
{
    // Projection matrix
    projectionMatrix_ = window_->clipCorrectionMatrix(); // adjust for Vulkan-OpenGL clip space differences
    const QSize sz = window_->swapChainImageSize();
    constexpr float verticalAngle{45.f};
    constexpr float nearPlane{0.01f};
    constexpr float farPlane{100.f};
    const float aspectRatio = static_cast<float>(sz.width()) / static_cast<float>(sz.height());
    projectionMatrix_.perspective(verticalAngle, aspectRatio, nearPlane, farPlane);
    projectionMatrix_.translate(0.f, 0.f, -5.5f);

    swapChain_ = std::make_unique<galaxias::TempSwapChain>(
        *physical_,
        window_->colorFormat(),
        [this]() { return window_->currentFramebuffer(); },
        //        [this]() { return
        VkExtent2D{(uint32_t)window_->swapChainImageSize().width(), (uint32_t)window_->swapChainImageSize().height()}
        //        ;}
    );

    std::unique_lock lock{stateMutex_};
    if (currentState_ != State::StopRequested)
    {
        currentState_ = State::Running;
    }
    stateCV_.notify_all();
}

void Renderer::releaseSwapChainResources()
{
    std::cout << "releaseSwapChainResources" << std::endl;
    swapChain_ = nullptr;
    window_->frameReady();
}

void Renderer::releaseResources()
{
    std::cout << "releaseResources" << std::endl;
    indexedVertexBuffers_.clear();
    uniforms_.clear();

    graphicsPipeline_ = nullptr;
    // if (pipelineCache_) {
    //   deviceFn_->vkDestroyPipelineCache(device_, pipelineCache_, nullptr);
    //   pipelineCache_ = nullptr;
    // }

    // descriptorSet_ = nullptr;

    if (descriptorSetLayout_)
    {
        deviceFn_->vkDestroyDescriptorSetLayout(device_, descriptorSetLayout_, nullptr);
        descriptorSetLayout_ = nullptr;
    }

    if (descriptorPool_)
    {
        deviceFn_->vkDestroyDescriptorPool(device_, descriptorPool_, nullptr);
        descriptorPool_ = nullptr;
    }

    if (buffer_)
    {
        deviceFn_->vkDestroyBuffer(device_, buffer_, nullptr);
        buffer_ = nullptr;
    }

    if (deviceMemory_)
    {
        deviceFn_->vkFreeMemory(device_, deviceMemory_, nullptr);
        deviceMemory_ = nullptr;
    }
}

void Renderer::startNextFrame()
{
    try
    {
        setViewport(commandBuffer_->current());

        {
            commandBuffer_->startRecording(*swapChain_);
            deviceFn_->vkCmdBindPipeline(
                commandBuffer_->current(), VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline_->raw());


            static float rot = 0.f;
            static float deltaRot = 0.02f;
            reinterpret_cast<VpUniforms*>(uniforms_[window_->currentFrame() * 2 + 0].get())->setRot(rot);
            rot += deltaRot;

            for (const auto& [vertices, indices] : indexedVertexBuffers_)
            {
                VkBuffer vertexBuffers[] = {vertices->buffer()};
                VkDeviceSize offsets[] = {0};
                deviceFn_->vkCmdBindVertexBuffers(commandBuffer_->current(), 0, 1, vertexBuffers, offsets);

                indices->bind(*physical_, *commandBuffer_);

                deviceFn_->vkCmdBindDescriptorSets(commandBuffer_->current(),
                                                   VK_PIPELINE_BIND_POINT_GRAPHICS,
                                                   dynamic_cast<GraphicsPipeline*>(graphicsPipeline_.get())->layout_,
                                                   0,
                                                   1,
                                                   &descriptorSet_[/*2 **/ window_->currentFrame() + 0],
                                                   0,
                                                   nullptr);

                deviceFn_->vkCmdDrawIndexed(
                    commandBuffer_->current(), static_cast<uint32_t>(indices->count()), 1, 0, 0, 0);
            }

            commandBuffer_->stopRecording({});
        }

        window_->frameReady();
    }
    catch (const std::runtime_error& exc)
    {
        std::cerr << "Exception caught during frame rendering: " << exc.what() << std::endl;
    }

    switch (currentState_)
    {
    case State::Running:
        window_->requestUpdate();
        break;
    case State::StopRequested:
    {
        std::cout << "Done rendering" << std::endl;
        std::unique_lock lock{stateMutex_};
        currentState_ = State::Stopped;
        stateCV_.notify_all();
        std::cout << "Stopped" << std::endl;
        break;
    }
    case State::Stopped:
        break;
    }
}

VkCommandBuffer Renderer::beginRenderPass()
{
    VkClearColorValue clearColor = {{0.0f, 0.02f * (static_cast<float>(sin(m_rotation * 1e-2f)) + 1.f), 0.0f, 1.0f}};
    VkClearDepthStencilValue clearDS = {1.0f, 0};
    constexpr size_t numClearColors{3};
    VkClearValue clearValues[numClearColors];
    memset(clearValues, 0, sizeof(clearValues));
    clearValues[0].color = clearColor;
    clearValues[1].depthStencil = clearDS;
    clearValues[2].color = clearColor;

    VkRenderPassBeginInfo rpBeginInfo;
    memset(&rpBeginInfo, 0, sizeof(rpBeginInfo));
    rpBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpBeginInfo.renderPass = window_->defaultRenderPass();
    rpBeginInfo.framebuffer = window_->currentFramebuffer();
    const QSize sz = window_->swapChainImageSize();
    rpBeginInfo.renderArea.extent.width = sz.width();
    rpBeginInfo.renderArea.extent.height = sz.height();
    rpBeginInfo.clearValueCount = numClearColors;
    rpBeginInfo.pClearValues = clearValues;

    VkCommandBuffer cmdBuf = window_->currentCommandBuffer();
    deviceFn_->vkCmdBeginRenderPass(cmdBuf, &rpBeginInfo, VK_SUBPASS_CONTENTS_INLINE);
    return cmdBuf;
}

void Renderer::setViewport(const VkCommandBuffer& cmdBuf)
{
    const QSize sz = window_->swapChainImageSize();
    VkViewport viewport;
    viewport.x = 0;
    viewport.y = 0;
    viewport.width = sz.width();
    viewport.height = sz.height();
    viewport.minDepth = 0.f;
    viewport.maxDepth = 1.f;
    deviceFn_->vkCmdSetViewport(cmdBuf, 0, 1, &viewport);

    VkRect2D scissor;
    scissor.offset.x = 0;
    scissor.offset.y = 0;
    scissor.extent.width = viewport.width;
    scissor.extent.height = viewport.height;
    deviceFn_->vkCmdSetScissor(cmdBuf, 0, 1, &scissor);
}

// void Renderer::endRenderPass(const VkCommandBuffer& cmdBuf) {
// deviceFn_->vkCmdEndRenderPass(cmdBuf); }

} // namespace galaxias
