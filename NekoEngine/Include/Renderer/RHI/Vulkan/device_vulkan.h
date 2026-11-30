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

            std::unique_ptr<class InstanceVulkan> instance;

        public:

            explicit DeviceVulkan(void* window);
            ~DeviceVulkan() override;

            Result Submit(ICommandBuffer* _cmdBuffer, ISwapchain* _swapchain, IFence* _fence) override;

            std::unique_ptr<ISwapchain>           CreateSwapchain(void* _window) override;
            std::unique_ptr<ICommandPool>         CreateCommandPool() override;
            std::unique_ptr<IFence>               CreateFence(bool _signaled) override;
            std::unique_ptr<IPipeline>            CreatePipeline(const struct GraphicsPipelineDesc& _graphicsPipelineDesc) override;
            std::unique_ptr<IDescriptorPool>      CreateDescriptorPool(uint32_t _maxSets) override;
            std::unique_ptr<IDescriptorSet>       CreateDescriptorSet(IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IBuffer* _uniformBuffer) override;
            std::unique_ptr<IDescriptorSetLayout> CreateDescriptorSetLayout(const DescriptorSetLayoutDesc& _desc) override;
            std::unique_ptr<IBuffer>              CreateBuffer(ICommandPool* _commandPool, BufferDesc& _bufferDesc) override;
            std::unique_ptr<IShader>              CreateShader(const char* _shaderPath, ShaderType _type) override;

            void WaitIdle() override;

            VkDevice GetHandle() const
            {
                return device;
            }

            class InstanceVulkan& GetInstanceHandle() const
            {
                return *instance;
            }

            VkPhysicalDevice GetPhysicalDeviceHandle() const
            {
                return m_physicalDevice;
            }

            SwapChainSupportDetails GetVulkanDeviceSwapchainData() const
            {
                return swapchainSupportData;
            }

            VkQueue GetGraphicsQueueHandle() const
            {
                return graphicsQueueHandle;
            }

            VkQueue GetVulkanPresentQueueHandle() const
            {
                return presentQueueHandle;
            }

            uint32_t GetGraphicsQueue()
            {
                return graphicsQueue.GetQueue().value();
            }

            uint32_t GetPresentQueue()
            {
                return presentQueue.GetQueue().value();
            }

        private:

            void PickPhysicalDevice(VkInstance instance, VkSurfaceKHR _surface);

            bool IsDeviceSuitable(VkSurfaceKHR _surface);

            SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR _surface);

            bool CheckDeviceExtensionSupport(VkPhysicalDevice device);

            void FindQueueFamilies(VkSurfaceKHR _surface);
    };
} // namespace RHI
