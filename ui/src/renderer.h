#pragma once

#include <QVulkanWindowRenderer>

#include <ui/shader_info.h>

#include <condition_variable>

namespace galaxias
{

class CommandPool;
class DataTransferCommand;
class DescriptorPool;
class Device;
class Frame;
class GraphicsPipeline;
class IndexBuffer;
class IIndexedVertices;
class Queue;
class ShaderMap;
class VertexBuffer;

class Renderer : public QVulkanWindowRenderer
{
public:
    Renderer(QVulkanWindow* window, std::vector<ShaderInfo>&& shaders);
    ~Renderer();

    void initResources() override;
    void initSwapChainResources() override;
    void releaseSwapChainResources() override;
    void releaseResources() override;

    void startNextFrame() override;

    void createIndexedVertexBuffer(const IIndexedVertices& indexedVertices);
    void createUniforms();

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

private:
    QVulkanWindow* window_;
    VkDevice device_;
    QVulkanDeviceFunctions* deviceFn_;
    std::vector<ShaderInfo> shaders_;

    std::unique_ptr<Device> physical_;
    std::unique_ptr<Queue> transferQueue_;

    std::unique_ptr<CommandPool> commandPool_;
    std::shared_ptr<DataTransferCommand> transferCommandBuffer_;

    std::vector<std::pair<std::shared_ptr<VertexBuffer>, std::shared_ptr<IndexBuffer>>> indexedVertexBuffers_;

    VkDeviceMemory deviceMemory_;
    VkBuffer buffer_;

    using FrameVector = std::vector<std::shared_ptr<Frame>>;
    FrameVector frameData_;
    FrameVector::iterator currentFrame_;
    FrameVector::iterator nextFrame_;

    std::unique_ptr<DescriptorPool> descriptorPool_;
    std::vector<GraphicsPipeline> pipelines_;

    //    float m_green = 0.f;
    float m_rotation = 0.2f;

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
    QVulkanWindowRenderer* createRenderer() override;

    void closeEvent(QCloseEvent*) override;

    void setShaders(std::vector<ShaderInfo>&& shaders);

    void addObject(const IIndexedVertices& indexedVertices);

    bool waitUntilRunning();

private:
    std::vector<ShaderInfo> initShaders_; // Shader data, at initialisation only !
    Renderer* renderer_;
};

} // namespace galaxias
