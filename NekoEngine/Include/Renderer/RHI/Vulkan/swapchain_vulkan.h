#pragma once

#include <RHI/Include/i_swapchain.h>
#include <RHI/Vulkan/vulkan_pch.h>


DECLARE_LOG_CATEGORY_EXTERN(LogRHISwapchainVulkan)

namespace RHI
{
    class IDevice;
    class IFramebuffer;

    class SwapchainVulkan : public ISwapchain
    {
            struct RenderTarget
            {
                    VkImage     image;
                    VkImageView imageView;
            };

            VkSwapchainKHR            swapChain;
            VkFormat                  swapChainImageFormat;
            VkExtent2D                swapChainExtent;
            std::vector<RenderTarget> renderTargets;

        public:

            SwapchainVulkan() = default;
            ~SwapchainVulkan() override;

            Result AcquireNextImage(IDevice* _device, ISemaphore* _semaphore, uint32_t& _imageIndex) override;

            void CreateSwapchain(void* window, IDevice* _device, ISurface* _surface) override;
            void DestroySwapchain(IDevice* _device) override;

            SwapchainVulkan* Get_API_Vulkan() override { return this; }

            VkSwapchainKHR GetVulkanSwapchainHandle() const { return swapChain; }

            VkFormat GetVulkanSwapchainImageFormat() const { return swapChainImageFormat; }

            VkExtent2D GetVulkanSwapchainExtent() const { return swapChainExtent; }

            uint32_t GetWidth() const override { return swapChainExtent.width; }

            uint32_t GetHeight() const override { return swapChainExtent.height; }

            uint32_t GetFrameCount() const override {return (uint32_t)renderTargets.size(); }

            RenderTarget* GetRenderTarget(uint32_t index) { return &renderTargets[index]; }

        private:

            VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& _availableFormats);
            VkPresentModeKHR   ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& _availablePresentModes);
            VkExtent2D         ChooseSwapExtent(void* _window, const VkSurfaceCapabilitiesKHR& _capabilities);
            void               CreateImageViews(IDevice* _device);
    };
} // namespace RHI
