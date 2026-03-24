#include "device.h"

#include "utils.h"

#include <stdexcept>
#include <vector>

namespace galaxias
{

namespace
{

template <class T>
class SimpleWrapper : public ISimpleWrapper<T>
{
public:
    SimpleWrapper(const T& raw)
        : raw_{raw}
    {
    }

    ~SimpleWrapper() = default;

    T raw() const override { return raw_; }

private:
    const T raw_;
};

class PhysicalDeviceWrapper : public IPhysicalDeviceWrapper
{
public:
    PhysicalDeviceWrapper(const VkPhysicalDevice& raw)
        : raw_{raw}
    {
    }

    ~PhysicalDeviceWrapper() = default;

    VkPhysicalDevice raw() const override { return raw_; }

    uint32_t graphicsFamily() const override { return graphicsFamily_; }
    uint32_t presentFamily() const override { return presentFamily_; }

    uint32_t graphicsFamily_ = -1;
    uint32_t presentFamily_ = -1;

private:
    const VkPhysicalDevice raw_;
};

} // namespace

Device::Device(std::unique_ptr<ISimpleWrapper<VkSurfaceKHR>>&& surface,
               std::unique_ptr<IPhysicalDeviceWrapper>&& physical,
               std::unique_ptr<ISimpleWrapper<VkDevice>>&& logical,
               std::unique_ptr<IFunctions>&& functions)
    : surface_{std::move(surface)}
    , physical_{std::move(physical)}
    , logical_{std::move(logical)}
    , functions_{std::move(functions)}
{
    VkPhysicalDeviceProperties physicalProperties;
    functions_->vkGetPhysicalDeviceProperties(physical_->raw(), &physicalProperties);
    alignmentBytes_ = physicalProperties.limits.minUniformBufferOffsetAlignment;

    // Memory properties
    functions_->vkGetPhysicalDeviceMemoryProperties(physical_->raw(), &memProperties_);
}

Device::Device(VkPhysicalDevice physical,
               VkDevice device,
               std::unique_ptr<IFunctions>&& functions,
               VkSurfaceKHR surface,
               VkDeviceSize alignmentBytes)
    : surface_{std::make_unique<SimpleWrapper<VkSurfaceKHR>>(surface)}
    , physical_{std::make_unique<PhysicalDeviceWrapper>(physical)}
    , logical_{std::make_unique<SimpleWrapper<VkDevice>>(device)}
    , functions_{std::move(functions)}
    , alignmentBytes_{alignmentBytes}
{
    // Memory properties
    functions_->vkGetPhysicalDeviceMemoryProperties(physical, &memProperties_);

    // Queue families
    uint32_t queueFamilyCount = 0;
    functions_->vkGetPhysicalDeviceQueueFamilyProperties(physical, &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    functions_->vkGetPhysicalDeviceQueueFamilyProperties(physical, &queueFamilyCount, queueFamilies.data());
    size_t found = 0;
    for (size_t i = 0; i < queueFamilies.size(); ++i)
    {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            static_cast<PhysicalDeviceWrapper&>(*physical_).graphicsFamily_ = i;
            ++found;
        }

        VkBool32 presentSupport = false;
        ensure(functions_->vkGetPhysicalDeviceSurfaceSupport(physical, i, surface, &presentSupport),
               "Get physical device surface support");

        if (presentSupport)
        {
            static_cast<PhysicalDeviceWrapper&>(*physical_).presentFamily_ = i;
            ++found;
        }

        if (found >= 2)
        {
            break;
        }
    }
}

Device::~Device() {
    int a = 0;
}

uint32_t Device::graphicsFamilyQueue() const { return physical_->graphicsFamily(); }

uint32_t Device::presentFamilyQueue() const { return physical_->presentFamily(); }
// uint32_t Device::graphicsFamilyQueue() const
//{

//    int i = 0;
//    for (const auto& queueFamily : queueFamilies)
//    {
//        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
//        {
//            indices.graphicsFamily = i;
//        }

//        VkBool32 presentSupport = false;
//        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

//        if (presentSupport)
//        {
//            indices.presentFamily = i;
//        }

//        if (indices.isComplete())
//        {
//            break;
//        }

//        i++;
//    }
//}

uint32_t Device::memoryType(uint32_t typeFilter, VkMemoryPropertyFlags props) const
{
    for (uint32_t i = 0; i < memProperties_.memoryTypeCount; i++)
    {
        if ((typeFilter & (1 << i)) && (memProperties_.memoryTypes[i].propertyFlags & props) == props)
        {
            return i;
        }
    }

    throw std::runtime_error("failed to find suitable memory type!");
}

} // namespace galaxias
