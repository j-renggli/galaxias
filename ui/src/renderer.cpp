#include "renderer.h"

#include "vulkan/buffer/index.h"
#include "vulkan/buffer/shader.h"
#include "vulkan/buffer/shader_module.h"
#include "vulkan/buffer/uniform.h"
#include "vulkan/buffer/vertex.h"
#include "vulkan/command/buffer.h"
#include "vulkan/device.h"
#include "vulkan/pipeline/descriptor.h"
#include "vulkan/pipeline/descriptor_set.h"
#include "vulkan/pipeline/descriptor_set_layout.h"
#include "vulkan/pipeline/pipeline.h"
#include "vulkan/queue/queue.h"
#include "vulkan/render/frame.h"
#include "vulkan/render/swap_chain.h"
#include "vulkan/utils.h"
#include <core/files.h>
#include <ui/indexed_vertices.h>

#include <QVulkanFunctions>

#include <iostream>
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
    renderer_->createUniforms();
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
    buffer_ = nullptr;
    // Uniform buffers
    // descriptorSet_ = nullptr;
    indexedVertexBuffers_.clear();
    // Semaphores
    // Fences
    transferCommandBuffer_ = nullptr;

    transferQueue_ = nullptr;

    frameData_.clear();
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

    physical_ = std::make_unique<Device>(window_->physicalDevice(),
                                         device_,
                                         std::make_unique<QtFunctionLoader>(*window_->vulkanInstance()),
                                         window_->vulkanInstance()->surfaceForWindow(window_),
                                         window_->physicalDeviceProperties()->limits.minUniformBufferOffsetAlignment);

    //    isDeviceSuitable(*physical_); //, window_->physicalDevice());

    // createPipelineCache();
    // createPipelineLayout();

    transferQueue_ = std::make_unique<TransferQueue>(*physical_);

    descriptorPool_ = std::make_unique<DescriptorPool>(*physical_, 128);

    commandPool_ = std::make_unique<CommandPool>(*physical_);
    transferCommandBuffer_ = commandPool_->createDataTransferBuffers(*transferQueue_, 1, true).at(0);

    const int concurrentFrameCount = QVulkanWindow::MAX_CONCURRENT_FRAME_COUNT;
    for (int i = 0; i < concurrentFrameCount; ++i)
    {
        frameData_.push_back(std::make_shared<Frame>(*physical_)); //, *graphicsQueue_)); //, *descriptorPool_));
    }

    currentFrame_ = frameData_.begin();
    nextFrame_ = currentFrame_ + 1;
    setupDescriptor();
}

void Renderer::initSwapChainResources()
{
    // Called whenever the swap chain is created or resized !

    for (auto& frameData : frameData_)
    {
        frameData->setSwapChain(std::make_shared<galaxias::TempSwapChain>(
            *physical_,
            std::array<VkFormat, 2>{{window_->colorFormat(), window_->depthStencilFormat()}},
            [this]() { return window_->currentFramebuffer(); },
            VkExtent2D{(uint32_t)window_->swapChainImageSize().width(),
                       (uint32_t)window_->swapChainImageSize().height()}));

        for (auto& [_, stuff] : descriptorSetLayouts_)
        {
            // std::cout << "New dsl" << std::endl;
            VkVertexInputBindingDescription bindingDescription{
                .binding = 0, .stride = sizeof(Vertex), .inputRate = VK_VERTEX_INPUT_RATE_VERTEX};

            std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions{
                VkVertexInputAttributeDescription{
                    .location = 0, .binding = 0, .format = VK_FORMAT_R32G32B32_SFLOAT, .offset = offsetof(Vertex, pos)},
                VkVertexInputAttributeDescription{.location = 1,
                                                  .binding = 0,
                                                  .format = VK_FORMAT_R32G32B32_SFLOAT,
                                                  .offset = offsetof(Vertex, col)}};

            stuff.pipeline = std::make_shared<GraphicsPipeline>(*physical_,
                                                                *stuff.shader,
                                                                frameData->swapChain(),
                                                                bindingDescription,
                                                                attributeDescriptions,
                                                                // stuff.descriptorSetLayout->createPipelineLayout());
                                                                stuff.descriptorSetLayout->rawPipeline());
        }
    }

    std::unique_lock lock{stateMutex_};
    if (currentState_ != State::StopRequested)
    {
        currentState_ = State::Running;
    }
    stateCV_.notify_all();
}

void Renderer::setupDescriptor()
{
    auto setLayout = std::make_shared<DescriptorSetLayout>(*physical_, 2);
    auto& stuff = descriptorSetLayouts_[2];
    stuff.descriptorSetLayout = setLayout;
    stuff.shader = createShader();
}

std::shared_ptr<Shader> Renderer::createShader(/*const DescriptorSetLayout& layout*/)
{
    auto shader = std::make_shared<Shader>(*physical_);
    const auto folder = std::filesystem::path{"shaders"};
    shader->addShader(FilesManager::loadFile(folder / "simple_vert.spv"), VK_SHADER_STAGE_VERTEX_BIT, "main");
    shader->addShader(FilesManager::loadFile(folder / "simple_frag.spv"), VK_SHADER_STAGE_FRAGMENT_BIT, "main");
    return shader;
}

void Renderer::createIndexedVertexBuffer(const IIndexedVertices& indexedVertices)
{
    try
    {
        std::cout << "Creating" << std::endl;
        indexedVertexBuffers_.push_back(
            std::make_pair(VertexBuffer::create(*physical_, *transferCommandBuffer_, indexedVertices.vertices()),
                           IndexBuffer::create(*physical_, *transferCommandBuffer_, indexedVertices.indices())));
    }
    catch (const std::exception& exc)
    {
        std::cout << exc.what() << std::endl;
        throw;
    }

    return;
}

void Renderer::createUniforms()
{
    for (auto& frameData : frameData_)
    {
        frameData->addUniform(1.5);
        frameData->addUniform(-0.5);
    }
}

void Renderer::releaseSwapChainResources()
{
    std::cout << "releaseSwapChainResources" << std::endl;
    for (auto& frameData : frameData_)
    {
        frameData->setSwapChain(nullptr);
    }
    window_->frameReady();
}

void Renderer::releaseResources()
{
    std::cout << "releaseResources" << std::endl;
    indexedVertexBuffers_.clear();

    commandPool_ = nullptr;

    descriptorSetLayouts_.clear();
    descriptorPool_ = nullptr;
    frameData_.clear();
    currentFrame_ = frameData_.end();
    nextFrame_ = frameData_.end();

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
        Frame& current = **currentFrame_; // TODO: Not always the same
        const QSize sz = window_->swapChainImageSize();
        current.startRecording(/**swapChain_, */ sz.width(), sz.height());

        current.descriptors.clear();

        // All buffers using the same shader from this pipeline are drawn now.
        auto it = descriptorSetLayouts_.begin();

        deviceFn_->vkCmdBindPipeline(
            current.commandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, it->second.pipeline->raw());

        VkDescriptorBufferInfo camUbi = current.cameraBI();
        static size_t k = 0;
        constexpr float rot = 0.06f;
        constexpr float rad = 1.2f;
        static math::Mat4<float> rota{{1.f, 0.f, 0.f, 0.f},
                                      {0.f, (float)cos(rot), -(float)sin(rot), 0.f},
                                      {0.f, (float)sin(rot), (float)cos(rot), 0.f},
                                      {0.f, 0.f, 0.f, 1.f}};
        const size_t nbRot = std::min(k++, frameData_.size());

        for (const auto& [vertices, indices] : indexedVertexBuffers_)
        {
            VkBuffer vertexBuffers[] = {vertices->buffer()};
            VkDeviceSize offsets[] = {0};
            auto commandBuffer = current.commandBuffer(); // TODO: Use transfer buffer for uploads before the rest !
            deviceFn_->vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);

            indices->bind(*physical_, commandBuffer);

            for (auto& uniform : current.uniforms())
            {
                auto modu = dynamic_pointer_cast<ModelUniform>(uniform);
                auto& modmod = modu->model();
                for (size_t i = 0; i < nbRot; ++i)
                {
                    modmod = rota * modmod;
                }
                uniform->update();
                VkDescriptorBufferInfo ubi{.buffer = uniform->buffer(), .offset = 0, .range = uniform->size()};

                constexpr size_t nbBindings = 2;
                std::array<VkDescriptorBufferInfo, nbBindings> bis = {{camUbi, ubi}};
                std::array<VkWriteDescriptorSet, nbBindings> writeSet;

                auto desc = descriptorPool_->createSet(*it->second.descriptorSetLayout);
                current.descriptors.push_back(desc);
                for (size_t iUnif = 0; iUnif < nbBindings; ++iUnif)
                {
                    writeSet[iUnif] = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                       .pNext = nullptr,
                                       .dstSet = desc->set(),
                                       .dstBinding = static_cast<uint32_t>(iUnif),
                                       .dstArrayElement = 0,
                                       .descriptorCount = 1,
                                       .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                       .pImageInfo = nullptr,
                                       .pBufferInfo = &bis[iUnif],
                                       .pTexelBufferView = nullptr};
                }

                physical_->functions().vkUpdateDescriptorSets(device_, writeSet.size(), writeSet.data(), 0, nullptr);
                VkDescriptorSet descSet = desc->set();
                deviceFn_->vkCmdBindDescriptorSets(commandBuffer,
                                                   VK_PIPELINE_BIND_POINT_GRAPHICS,
                                                   it->second.descriptorSetLayout->rawPipeline(), // pipelineBindPoint
                                                   0,                                             // layout
                                                   1,                                             // firstSet
                                                   &descSet,                                      // descriptorSetCount
                                                   0,
                                                   nullptr);

                deviceFn_->vkCmdDrawIndexed(commandBuffer, static_cast<uint32_t>(indices->count()), 1, 0, 0, 0);
            }
        }
        current.stopRecording();

        currentFrame_ = nextFrame_;
        if (++nextFrame_ == frameData_.end())
        {
            nextFrame_ = frameData_.begin();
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

} // namespace galaxias
