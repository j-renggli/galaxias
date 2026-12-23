#include <ui/ui.h>

#include "renderer.h"
#include "ui.h"
#include <ui/indexed_vertices.h>
#include <ui/moveable.h>

#include <QGuiApplication>
#include <QLoggingCategory>
#include <QtWidgets/QWidget>

#include <chrono>
#include <iostream>
#include <thread>

namespace galaxias
{

std::unique_ptr<IUI> IUI::create(int argc, char* argv[]) { return std::make_unique<UI>(argc, argv); }

UI::UI(int argc, char* argv[])
    : argc_{argc}
    , argv_{argv}
{
}

UI::~UI() = default;

void UI::addObject(std::unique_ptr<IMoveable>&& moveable)
{
    std::cout << "Add object " << moveable_.size() << std::endl;
    moveable_.push_back(std::move(moveable));
    if (window_)
    {
        window_->addObject(*moveable_.back()->geometry());
    }
    else
    {
        std::cout << "Failed due to no window !" << std::endl;
    }
    std::cout << "Added object " << moveable_.size() << std::endl;
}

bool UI::waitUntilRunning()
{
    for (size_t i = 0; i < 1000; ++i) // Abandon after 10s
    {
        {
            std::unique_lock lock{startMutex_};
            if (window_ && window_->waitUntilRunning())
            {
                return true;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{10});
    }
    return false;
}

void UI::requestStop() { window_->close(); }

int UI::run()
{
    QGuiApplication app(argc_, argv_);

    QLoggingCategory::setFilterRules("qt.vulkan=true");

    QVulkanInstance inst;
    //    inst.setExtensions({"VK_KHR_surface"});
    // Add validation layer to get debug information
    inst.setLayers({"VK_LAYER_KHRONOS_validation"});
    if (!inst.create())
    {
        qFatal("Failed to create Vulkan instance: %d", inst.errorCode());
    }

    const auto ext = inst.extensions();
    for (const auto& ex : ext)
    {
        std::cout << QString::fromLocal8Bit(ex).toStdString() << std::endl;
    }

    //    VulkanWindow w;
    {
        std::unique_lock lock{startMutex_};
        window_ = std::make_unique<VulkanWindow>();
    }
    std::cout << "Window created" << std::endl;
    window_->setVulkanInstance(&inst);
    //    auto devices = w.availablePhysicalDevices();
    //    for (const auto& dev : devices)
    //    {
    //        std::cout << dev.deviceType << std::endl;
    //    }

    window_->resize(1024, 768);
    try
    {
        window_->show();
    }
    catch (const std::exception& exc)
    {
        const std::string asdf = exc.what();
        //        int a = 0;
    }
    catch (...)
    {
        //        int b = 0;
    }
    //    VkResult vkCreateInstance(
    //        const VkInstanceCreateInfo* pCreateInfo,
    //        const VkAllocationCallbacks* pAllocator,
    //        VkInstance* instance) {

    //        if (pCreateInfo == nullptr || instance == nullptr) {
    //            log("Null pointer passed to required parameter!");
    //            return VK_ERROR_INITIALIZATION_FAILED;
    //        }

    //        return real_vkCreateInstance(pCreateInfo, pAllocator, instance);
    //    }
    const int status = app.exec();

    //    window_->cleanup();
    window_ = nullptr;

    return status;
}

} // namespace galaxias
