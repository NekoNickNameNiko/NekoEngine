#pragma once

#include <RHI/Include/rhi_pch.h>
#include <Renderer/renderer.h>
#include <Logs/log_macro.h>

#include <Managers/time_manager.h>
#include <Managers/resource_manager.h>

DECLARE_LOG_CATEGORY_EXTERN(LogApplication)

const uint32_t WIDTH  = 800;
const uint32_t HEIGHT = 600;

// Only test

namespace Window
{
    class IWindow;
}

class Application
{
    public:

        void Run();

    private:

        std::unique_ptr<Window::IWindow> window;
        std::unique_ptr<ResourceManager> resourceManager;
        Renderer                         renderer;
        TimeManager                      timeManager;

        void InitWindow();

        void MainLoop();

        void Cleanup();
};
