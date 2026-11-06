#include <game/game.h>

#include "simple_body.h"
#include <system/system.h>
#include <ui/ui.h>

#include <iostream>
#include <thread>

namespace galaxias
{

struct Game::Impl
{
    void Run();

    std::unique_ptr<system::ISystem> system_;
    std::unique_ptr<IUI> ui_;
};

void Game::Impl::Run()
{
    // Wait for initialisation; TODO: signal !
    std::this_thread::sleep_for(std::chrono::milliseconds(800));
    std::cout << "I'm on my own" << std::endl;

    const auto com = system_->attractor();

    ui_->addObject(std::make_unique<SimpleBody>(com));
}

Game::Game()
    : impl_{std::make_unique<Impl>()}
{
}

Game::~Game() = default;

int Game::Run(int argc, char* argv[])
{
    impl_->system_ = system::ISystem::create(system::SystemIdentifier::fromValue(0));

    impl_->ui_ = IUI::create(argc, argv);

    std::thread thread{&Impl::Run, impl_.get()};

    int rc = impl_->ui_->run();

    std::cout << "Please join" << std::endl;
    thread.join();
    std::cout << "Joined" << std::endl;
    return rc;
}

} // namespace galaxias
