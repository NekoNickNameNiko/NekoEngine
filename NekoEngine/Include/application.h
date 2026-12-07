#pragma once

#include <RHI/Include/rhi_pch.h>
#include <Renderer/renderer.h>
#include <Logs/log_macro.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIVulkan)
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
        Renderer                         renderer;

        // Feature
        // Resize
        bool framebufferResized = false;

        void InitWindow();

        static void framebufferResizeCallback(void* window, int width, int height)
        {
            Application* app        = static_cast<Application*>(SDL_GetWindowData((SDL_Window*)window, "app"));
            app->framebufferResized = true;
        }

        void MainLoop();

        void Cleanup();
};
