#pragma once

#include <ui/ui.h>

#include <QGuiApplication>

namespace galaxias
{

class VulkanWindow;

class UI : public IUI
{
public:
    UI(int argc, char* argv[]);
    ~UI() override;

    void addObject(std::unique_ptr<IMoveable>&& moveable) override;

    int run(std::vector<ShaderInfo>&& shaders) override;

    bool waitUntilRunning() override;
    void requestStop() override;

private:
    int argc_;
    char** argv_;

    std::unique_ptr<VulkanWindow> window_;

    std::vector<std::unique_ptr<IMoveable>> moveable_;

    std::mutex startMutex_;
};

} // namespace galaxias
