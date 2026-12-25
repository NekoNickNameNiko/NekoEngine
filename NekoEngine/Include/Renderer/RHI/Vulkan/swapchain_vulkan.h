#pragma once

#include <vector>

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_swapchain.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISwapchainVulkan)

struct VkSwapchainKHR_T;

namespace Window
{
    class IWindow;
}

namespace RHI
{
    class SwapchainVulkan : public ISwapchain
    {
            std::unique_ptr<struct SwapchainState> swapchainState;
            // Used to create this swapchain
            class DeviceVulkan&                  device;
            std::unique_ptr<class SurfaceVulkan> surface;

            std::vector<class SemaphoreVulkan*> imageAvailable;
            std::vector<class SemaphoreVulkan*> renderFinished;

            std::vector<std::unique_ptr<class ITexture>>     textures;
            std::vector<std::unique_ptr<class ITextureView>> textureViews;

            int      currentFrame = 0;
            uint32_t imageIndex   = 0;

            Window::IWindow* window;

        public:

            explicit SwapchainVulkan(DeviceVulkan& _device, Window::IWindow* _window);
            ~SwapchainVulkan() override;

            Result AcquireNextImage(int _frameIndex) override;
            Result Present() override;
            Result Resize() override;

            class ITexture*          GetCurrentTexture() const override;
            class ITextureView*      GetCurrentTextureView() const override;
            class SemaphoreVulkan*   GetAcquireSemaphore() const;
            class SemaphoreVulkan*   GetRenderFinishedSemaphore() const;
            struct VkSwapchainKHR_T* GetHandle() const;

            enum class Format GetFormat() const override;
            uint32_t          GetWidth() const override;
            uint32_t          GetHeight() const override;
            uint32_t          GetFrameCount() const override;
            uint32_t          GetImageIndex() const override;

        private:

            Result CreateSwapchain(VkSwapchainKHR_T* _oldSwapchain);
    };
} // namespace RHI
