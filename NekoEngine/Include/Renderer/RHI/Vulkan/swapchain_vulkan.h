#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_swapchain.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISwapchainVulkan)

namespace RHI
{
    class SwapchainVulkan : public ISwapchain
    {
            struct RenderTarget
            {
                    VkImage                              image;
                    VkImageView                          imageView;
                    std::unique_ptr<class TextureVulkan> texture;
            };

            VkSwapchainKHR            swapChain;
            VkFormat                  swapChainImageFormat;
            VkExtent2D                swapChainExtent;
            std::vector<RenderTarget> renderTargets;

            // Used to create this swapchain
            class DeviceVulkan&                  device;
            std::unique_ptr<class SurfaceVulkan> surface;

            std::vector<class SemaphoreVulkan*> imageAvailable;
            std::vector<class SemaphoreVulkan*> renderFinished;

            int      currentFrame = 0;
            uint32_t imageIndex   = 0;

        public:

            explicit SwapchainVulkan(DeviceVulkan& _device, void* window);
            ~SwapchainVulkan() override;

            Result AcquireNextImage(int _frameIndex) override;
            Result Present() override;
            Result Resize(uint32_t _width, uint32_t _height) override;

            class ITexture* GetCurrentTexture() const override;

             class SemaphoreVulkan* GetAcquireSemaphore() const
            {
                 return imageAvailable[currentFrame];
             }

            class SemaphoreVulkan* GetRenderFinishedSemaphore() const
            {
                return renderFinished[imageIndex];
            }

            VkSwapchainKHR GetHandle() const
            {
                return swapChain;
            }

            VkFormat GetImageFormat() const
            {
                return swapChainImageFormat;
            }

            VkExtent2D GetExtent() const
            {
                return swapChainExtent;
            }

            uint32_t GetWidth() const override
            {
                return swapChainExtent.width;
            }

            uint32_t GetHeight() const override
            {
                return swapChainExtent.height;
            }

            uint32_t GetFrameCount() const override
            {
                return (uint32_t)renderTargets.size();
            }

            RenderTarget* GetRenderTarget(uint32_t _index)
            {
                return &renderTargets[_index];
            }

            uint32_t GetImageIndex() const override
            {
                return imageIndex;
            }

        private:

            VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& _availableFormats);
            VkPresentModeKHR   ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& _availablePresentModes);
            VkExtent2D         ChooseSwapExtent(void* _window, const VkSurfaceCapabilitiesKHR& _capabilities);
            void               CreateImageViews();
            void               CreateSemaphoreA();
            void               CreateTexture();
    };
} // namespace RHI
