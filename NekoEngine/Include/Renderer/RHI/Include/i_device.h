#pragma once

#include "i_type.h"

namespace Window
{
    class IWindow;
}

namespace RHI
{
    class ISwapchain;
    class ICommandBuffer;
    class ICommandPool;
    class IFence;
    class IPipeline;
    class IBuffer;
    class IUniformBuffer;
    class IUniformBuffer;
    class IDescriptorSetLayout;
    class IDescriptorSet;
    class IDescriptorPool;
    class IShader;

    enum class Result;

    class IDevice
    {
        public:

            virtual ~IDevice() = default;

            virtual Result Submit(ICommandBuffer* _cmdBuffer, ISwapchain* _swapchain, IFence* _fence) = 0;

            virtual std::unique_ptr<ISwapchain>           CreateSwapchain()                                                                                                                  = 0;
            virtual std::unique_ptr<ICommandPool>         CreateCommandPool()                                                                                                                = 0;
            virtual std::unique_ptr<IFence>               CreateFence(bool _signaled = true)                                                                                                 = 0;
            virtual std::unique_ptr<IPipeline>            CreatePipeline(const struct GraphicsPipelineDesc& _graphicsPipelineDesc)                                                           = 0;
            virtual std::unique_ptr<IDescriptorPool>      CreateDescriptorPool(uint32_t _maxSets)                                                                                            = 0;
            virtual std::unique_ptr<IDescriptorSet>       CreateDescriptorSet(IDescriptorSetLayout* _layout, IDescriptorPool* _pool, const struct DescriptorWriteList& _descriptorWriteList) = 0;
            virtual std::unique_ptr<IDescriptorSetLayout> CreateDescriptorSetLayout(const DescriptorSetLayoutDesc& _desc)                                                                    = 0;
            virtual std::unique_ptr<IBuffer>              CreateBuffer(ICommandPool* _commandPool, BufferDesc& _bufferDesc)                                                                  = 0;
            virtual std::unique_ptr<IUniformBuffer>       CreateUniformBuffer(const void* _data, size_t _size)                                                                               = 0;
            virtual std::unique_ptr<IShader>              CreateShader(const ShaderDesc& _desc)                                                                                              = 0;

            virtual void WaitIdle() = 0;
    };

    // Create device depend of the api choose
    std::unique_ptr<IDevice> CreateDevice(RHI_API api, Window::IWindow* window);
} // namespace RHI
