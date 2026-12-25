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
    class IDescriptorSetLayout;
    class IDescriptorSet;
    class IDescriptorPool;
    class IShader;
    class ITexture;
    class ITextureView;
    class ISampler;
    class IRenderTarget;

    enum class Result;

    class IDevice
    {
        public:

            virtual ~IDevice() = default;

            virtual Result Submit(ICommandBuffer* _cmdBuffer, ISwapchain* _swapchain, IFence* _fence) = 0;

            virtual std::unique_ptr<ISwapchain>           CreateSwapchain()                                                                                                                  = 0;
            virtual std::unique_ptr<ICommandPool>         CreateCommandPool()                                                                                                                = 0;
            virtual std::unique_ptr<IFence>               CreateFence(bool _signaled = true)                                                                                                 = 0;
            virtual std::unique_ptr<IPipeline>            CreatePipeline(const GraphicsPipelineDesc& _graphicsPipelineDesc)                                                                  = 0;
            virtual std::unique_ptr<IDescriptorPool>      CreateDescriptorPool(uint32_t _maxSets)                                                                                            = 0;
            virtual std::unique_ptr<IDescriptorSet>       CreateDescriptorSet(IDescriptorSetLayout* _layout, IDescriptorPool* _pool, const struct DescriptorWriteList& _descriptorWriteList) = 0;
            virtual std::unique_ptr<IDescriptorSetLayout> CreateDescriptorSetLayout(const DescriptorSetLayoutDesc& _desc)                                                                    = 0;
            virtual std::unique_ptr<IBuffer>              CreateBuffer(ICommandPool* _commandPool, BufferDesc& _bufferDesc)                                                                  = 0;
            virtual std::unique_ptr<IShader>              CreateShader(const ShaderDesc& _desc)                                                                                              = 0;
            virtual std::unique_ptr<ITexture>             CreateTexture(const TextureDesc& _desc)                                                                                            = 0;
            virtual std::unique_ptr<ITextureView>         CreateTextureView(ITexture* _texture, const TextureViewDesc& _desc = {})                                                           = 0;
            virtual std::unique_ptr<ISampler>             CreateSampler(const SamplerDesc& _desc)                                                                                            = 0;
            virtual std::unique_ptr<IRenderTarget>        CreateRenderTarget(const RenderTargetDesc& _desc)                                                                                  = 0;

            virtual void WaitIdle() = 0;
    };

    // Create device depend of the api choose
    std::unique_ptr<IDevice> CreateDevice(RHI_API api, Window::IWindow* window);
} // namespace RHI
