#pragma once

#include <RHI/Vulkan/vulkan_pch.h>

#include <RHI/Include/i_render_hardware_interface.h>

#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/renderpass_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/shader_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/framebuffer_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/fence_vulkan.h>
#include <RHI/Vulkan/semaphore_vulkan.h>
namespace RHI
{
    class IRenderHardwareInterfaceVulkan : public IRenderHardwareInterface
    {
        public:

            virtual ~IRenderHardwareInterfaceVulkan() = default;

            void Initialize() override {}

            void Shutdown() override {}

            IInstance* CreateInstance() override { return new InstanceVulkan(); }
            ISurface* CreateSurface() override { return new SurfaceVulkan(); }
            IDevice* CreateDevice() override { return new DeviceVulkan(); }
            ISwapchain* CreateSwapchain() override { return new SwapchainVulkan(); }
            IRenderPass* CreateRenderPass() override { return new RenderPassVulkan(); }
            IDescriptorSetLayout* CreateDescriptorSetLayout() override { return new DescriptorSetLayoutVulkan(); }
            IShader* CreateShader() override { return new ShaderVulkan(); }
            IPipeline* CreatePipeline() override { return new PipelineVulkan(); }
            IFramebuffer* CreateFramebuffer() override { return new FramebufferVulkan(); }
            ICommandPool* CreateCommandPool() override { return new CommandPoolVulkan(); }
            IBuffer* CreateBuffer() override { return new BufferVulkan(); }
            IDescriptorPool* CreateDescriptorPool() override { return new DescriptorPoolVulkan(); }
            IDescriptorSet* CreateDescriptorSet() override { return new DescriptorSetVulkan(); };
            ICommandBuffer* CreateCommandBuffer() override { return new CommandBufferVulkan(); };
            IFence* CreateFence() override { return new FenceVulkan(); }
            ICommandBuffer* GetCommandBuffer() override { return new CommandBufferVulkan(); }
            ISemaphore* CreateSemaphoreA() override { return new SemaphoreVulkan(); }
    };
} // namespace RHI
