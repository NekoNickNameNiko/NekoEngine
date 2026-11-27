#pragma once

#include <vector>

#include "RHI/Include/i_device.h"
#include "RHI/Vulkan/vulkan_pch.h"
#include "RHI/Vulkan/queue_vulkan.h"

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDeviceVulkan)

namespace RHI
{
    struct SwapChainSupportDetails
    {
            VkSurfaceCapabilitiesKHR        capabilities;
            std::vector<VkSurfaceFormatKHR> formats;
            std::vector<VkPresentModeKHR>   presentModes;
    };

    class DeviceVulkan : public IDevice
    {

            VkDevice                device           = VK_NULL_HANDLE;
            VkPhysicalDevice        m_physicalDevice = VK_NULL_HANDLE;
            VkQueue                 graphicsQueueHandle;
            VkQueue                 presentQueueHandle;
            QueueVulkan             graphicsQueue;
            QueueVulkan             presentQueue;
            SwapChainSupportDetails swapchainSupportData;

        public:

            DeviceVulkan() = default;
            ~DeviceVulkan() override;

            Result Submit(ICommandBuffer* _cmdBuffer, ISemaphore* wait, ISemaphore* signal, IFence* _fence) override;
            Result Present(ISwapchain* _swapchain, ISemaphore* wait, uint32_t imageIndex) override;

            void WaitIdle() override;

            void CreateDevice(IInstance* _instance, ISurface* _surface) override;
            void DestroyDevice() override;

            DeviceVulkan* Get_API_Vulkan() override { return this; }

            VkDevice GetVulkanDeviceHandle() const { return device; }

            VkPhysicalDevice GetVulkanPhysicalDeviceHandle() const { return m_physicalDevice; }

            SwapChainSupportDetails GetVulkanDeviceSwapchainData() const { return swapchainSupportData; }

            VkQueue GetVulkanGraphicsQueueHandle() const { return graphicsQueueHandle; }

            VkQueue GetVulkanPresentQueueHandle() const { return presentQueueHandle; }

            uint32_t GetGraphicsQueue() { return graphicsQueue.GetQueue().value(); }

            uint32_t GetPresentQueue() { return presentQueue.GetQueue().value(); }

        private:

            void PickPhysicalDevice(VkInstance instance, VkSurfaceKHR _surface);

            bool IsDeviceSuitable(VkSurfaceKHR _surface);

            SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR _surface);

            bool CheckDeviceExtensionSupport(VkPhysicalDevice device);

            void FindQueueFamilies(VkSurfaceKHR _surface);
    };
} // namespace RHI
