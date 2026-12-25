#pragma once

#include <vector>

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_device.h>
#include <RHI/Vulkan/queue_vulkan.h>
#include <RHI/Include/i_render_target.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDeviceVulkan)

struct VkDevice_T;
struct VkPhysicalDevice_T;
struct VkQueue_T;
struct VkSurfaceKHR_T;
struct VkInstance_T;

namespace RHI
{
    class DeviceVulkan : public IDevice
    {

            VkDevice_T*         device           = nullptr;
            VkPhysicalDevice_T* m_physicalDevice = nullptr;
            VkQueue_T*          graphicsQueueHandle;
            VkQueue_T*          presentQueueHandle;
            QueueVulkan         graphicsQueue;
            QueueVulkan         presentQueue;

            std::unique_ptr<class InstanceVulkan> instance;
            Window::IWindow*                      window;

        public:

            explicit DeviceVulkan(Window::IWindow* _window);
            ~DeviceVulkan() override;

            Result Submit(ICommandBuffer* _cmdBuffer, ISwapchain* _swapchain, IFence* _fence) override;

            std::unique_ptr<ISwapchain>           CreateSwapchain() override;
            std::unique_ptr<ICommandPool>         CreateCommandPool() override;
            std::unique_ptr<IFence>               CreateFence(bool _signaled) override;
            std::unique_ptr<IPipeline>            CreatePipeline(const struct GraphicsPipelineDesc& _graphicsPipelineDesc) override;
            std::unique_ptr<IDescriptorPool>      CreateDescriptorPool(uint32_t _maxSets) override;
            std::unique_ptr<IDescriptorSet>       CreateDescriptorSet(IDescriptorSetLayout* _layout, IDescriptorPool* _pool, const struct DescriptorWriteList& _descriptorWriteList) override;
            std::unique_ptr<IDescriptorSetLayout> CreateDescriptorSetLayout(const DescriptorSetLayoutDesc& _desc) override;
            std::unique_ptr<IBuffer>              CreateBuffer(ICommandPool* _commandPool, struct BufferDesc& _bufferDesc) override;
            std::unique_ptr<IShader>              CreateShader(const ShaderDesc& _desc) override;
            std::unique_ptr<ITexture>             CreateTexture(const struct TextureDesc& _desc) override;
            std::unique_ptr<ITextureView>         CreateTextureView(ITexture* _texture, const struct TextureViewDesc& _desc = {}) override;
            std::unique_ptr<ISampler>             CreateSampler(const struct SamplerDesc& _desc) override;
            std::unique_ptr<IRenderTarget>        CreateRenderTarget(const struct RenderTargetDesc& _desc) override;

            void WaitIdle() override;

            VkDevice_T* GetHandle() const
            {
                return device;
            }

            class InstanceVulkan& GetInstanceHandle() const
            {
                return *instance;
            }

            VkPhysicalDevice_T* GetPhysicalDeviceHandle() const
            {
                return m_physicalDevice;
            }

            VkQueue_T* GetGraphicsQueueHandle() const
            {
                return graphicsQueueHandle;
            }

            VkQueue_T* GetPresentQueueHandle() const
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

            struct SwapChainSupportDetails QuerySwapChainSupport(VkSurfaceKHR_T* _surface) const;

        private:

            void PickPhysicalDevice(VkInstance_T* instance, VkSurfaceKHR_T* _surface);
            bool IsDeviceSuitable(VkSurfaceKHR_T* _surface);
            bool CheckDeviceExtensionSupport() const;
            void FindQueueFamilies(VkSurfaceKHR_T* _surface);
    };
} // namespace RHI
