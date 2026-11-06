#pragma once

#include <QVulkanWindowRenderer>

#include <condition_variable>

namespace galaxias
{

class CommandBuffer;
class DescriptorSet;
class Device;
class IndexBuffer;
class IIndexedVertices;
class ISwapChain;
class Pipeline;
class UniformBuffer;
class VertexBuffer;

class Renderer : public QVulkanWindowRenderer
{
public:
    Renderer(QVulkanWindow* window);
    ~Renderer();

    void initResources() override;
    void initSwapChainResources() override;
    void releaseSwapChainResources() override;
    void releaseResources() override;

    void startNextFrame() override;

    void createIndexedVertexBuffer(const IIndexedVertices& indexedVertices);

    void cleanup();

    bool waitUntilRunning();
    void requestStop();

private:
    struct BufferInfo
    {
        BufferInfo(VkDeviceSize vertexSize, VkDeviceSize uniformSize, VkDeviceSize alignmentSize);

        VkMemoryRequirements memReq;
        VkDeviceSize vertexAllocSize;
        VkDeviceSize uniformAllocSize;
    };

    //    void createBuffer(BufferInfo& info);
    void setupDescriptor();
    // void createPipelineCache();
    // void createPipelineLayout();

    VkCommandBuffer beginRenderPass();
    void setViewport(const VkCommandBuffer& cmdBuf);
    //    void endRenderPass(const VkCommandBuffer& cmdBuf);

private:
    QVulkanWindow* window_;
    VkDevice device_;
    QVulkanDeviceFunctions* deviceFn_;
    std::unique_ptr<ISwapChain> swapChain_;

    std::unique_ptr<Device> physical_;
    std::unique_ptr<CommandBuffer> commandBuffer_;
    std::vector<std::pair<std::shared_ptr<VertexBuffer>, std::shared_ptr<IndexBuffer>>> indexedVertexBuffers_;

    VkDeviceMemory deviceMemory_;
    VkBuffer buffer_;

    VkDescriptorPool descriptorPool_;
    VkDescriptorSetLayout descriptorSetLayout_;
    VkDescriptorSet descriptorSet_[QVulkanWindow::MAX_CONCURRENT_FRAME_COUNT];
    std::vector<std::shared_ptr<UniformBuffer>> uniforms_;

    std::unique_ptr<Pipeline> graphicsPipeline_;

    //    float m_green = 0.f;
    float m_rotation = 0.2f;

    QMatrix4x4 projectionMatrix_;

    enum class State
    {
        Running,
        StopRequested,
        Stopped,
    };
    State currentState_{State::Stopped};
    std::mutex stateMutex_;
    std::condition_variable stateCV_;
};

class VulkanWindow : public QVulkanWindow
{
public:
    //    ~VulkanWindow();
    QVulkanWindowRenderer* createRenderer() override;

    void closeEvent(QCloseEvent*) override;

    void addObject(const IIndexedVertices& indexedVertices);

    bool waitUntilRunning();

private:
    Renderer* renderer_;
};

} // namespace galaxias
