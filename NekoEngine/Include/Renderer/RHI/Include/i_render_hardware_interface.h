#pragma once

namespace RHI
{
     class IInstance;
     class ISurface;
     class IDevice;
     class ISwapchain;
     class IRenderPass;
     class IDescriptorSetLayout;
     class IShader;
     class IPipeline;
     class IFramebuffer;
     class ICommandPool;
     class IBuffer;
     class IDescriptorPool;
     class IDescriptorSet;
     class ICommandBuffer;
     class IFence;
     class ICommandBuffer;
     class ISemaphore;

    class IRenderHardwareInterface
    {
        public:

            virtual ~IRenderHardwareInterface() = default;
            virtual void Initialize()           = 0;
            virtual void Shutdown()             = 0;

            virtual IInstance*            CreateInstance()            = 0;
            virtual ISurface*             CreateSurface()             = 0;
            virtual IDevice*              CreateDevice()              = 0;
            virtual ISwapchain*           CreateSwapchain()           = 0;
            virtual IRenderPass*          CreateRenderPass()          = 0;
            virtual IDescriptorSetLayout* CreateDescriptorSetLayout() = 0;
            virtual IShader*              CreateShader()              = 0;
            virtual IPipeline*            CreatePipeline()            = 0;
            virtual IFramebuffer*         CreateFramebuffer()         = 0;
            virtual ICommandPool*         CreateCommandPool()         = 0;
            virtual IBuffer*              CreateBuffer()              = 0;
            virtual IDescriptorPool*      CreateDescriptorPool()      = 0;
            virtual IDescriptorSet*       CreateDescriptorSet()       = 0;
            virtual ICommandBuffer*       CreateCommandBuffer()       = 0;
            virtual IFence*               CreateFence()               = 0;
            virtual ICommandBuffer*       GetCommandBuffer()          = 0;
            virtual ISemaphore*           CreateSemaphoreA()           = 0;
    };
} // namespace RHI
