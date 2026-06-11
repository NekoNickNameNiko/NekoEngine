#pragma once

namespace RHI
{
    class IDevice;
    class ICommandPool;
    class ICommandBuffer;
    class BufferVulkan;

    enum class BufferType
    {
        VertexBuffer,
        IndexBuffer,
        UniformBuffer
    };

    class IBuffer
    {
        public:

            virtual ~IBuffer() = default;

            virtual void Bind(ICommandBuffer* _commandBuffer) = 0;

            virtual void Update(const void* _data, size_t _size) = 0;

            virtual void CreateBuffer(IDevice* _device, ICommandPool* _commandPool, BufferType _type, const void* _data = nullptr, uint32_t _size = 0) = 0;
            virtual void DestroyBuffer(IDevice* _device)                                                                                               = 0;

            virtual BufferVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
