#pragma once

namespace RHI
{
    class IDevice;
    class ICommandPool;
    class CommandBufferVulkan;

    class ICommandBuffer
    {
        public:

            virtual ~ICommandBuffer() = default;

            virtual void SetScissor(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
            virtual void SetViewport(float x, float y, float width, float height, float minDepth, float maxDepth) = 0;

            virtual void DrawIndex(uint32_t indexCount) = 0;

            virtual void CreateCommandBuffer(IDevice* _device, ICommandPool* _commandPool) = 0;
            virtual void DestroyCommandBuffer(IDevice* _device)                            = 0;

            virtual void Begin() = 0;
            virtual void End()   = 0;
            virtual void Reset() = 0;

            virtual CommandBufferVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
