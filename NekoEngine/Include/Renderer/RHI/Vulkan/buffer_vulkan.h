#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_buffer.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIBufferVulkan)

namespace RHI
{
    class BufferVulkan : public IBuffer
    {
            VkBuffer       handle;
            VkDeviceMemory memory;
            void*          mapped;

            BufferType type;

        public:

            BufferVulkan() = default;
            ~BufferVulkan() override;

            void CreateBuffer(IDevice* _device, ICommandPool* _commandPool, BufferType _type, const void* _data = nullptr, uint32_t _size = 0) override;
            void DestroyBuffer(IDevice* _device) override;

            void Bind(ICommandBuffer* _commandBuffer) override;

            void Update(const void* _data, size_t _size) override;

            VkBuffer& GetVulkanBufferHandle() { return handle; }

            VkDeviceMemory& GetVulkanBufferMemory() { return memory; }

            BufferVulkan* Get_API_Vulkan() override { return this; }

        private:

            void CreateBuffer(IDevice* _device, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);

            void CopyBuffer(IDevice* _device, ICommandPool* _commandPool, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

            void CreateUniformBuffers(IDevice* _device, uint32_t _size);

            void CreateVertexBuffer(IDevice* _device, ICommandPool* _commandPool, const void* _data, uint32_t _size);

            void CreateIndexBuffer(IDevice* _device, ICommandPool* _commandPool, const void* _data, uint32_t _size);

            uint32_t FindMemoryType(IDevice* _device, uint32_t typeFilter, VkMemoryPropertyFlags properties);
    };
} // namespace RHI
