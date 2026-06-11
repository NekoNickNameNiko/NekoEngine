#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_command_buffer.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHICommandBufferVulkan)

namespace RHI
{
    class CommandBufferVulkan : public ICommandBuffer
    {

            VkCommandBuffer commandBuffer;

        public:

            ~CommandBufferVulkan() = default;

            void SetScissor(uint32_t x, uint32_t y, uint32_t width, uint32_t height)                      override;
            void SetViewport(float x, float y, float width, float height, float minDepth, float maxDepth) override;

            void DrawIndex(uint32_t indexCount) override;

            void CreateCommandBuffer(IDevice* _device, ICommandPool* _commandPool) override;
            void DestroyCommandBuffer(IDevice* _device) override;

            void Begin() override;
            void End() override;
            void Reset() override;

            VkCommandBuffer& GetVulkanCommandBufferHandle() { return commandBuffer; }

            virtual CommandBufferVulkan* Get_API_Vulkan() override { return this; }
    };
} // namespace RHI
