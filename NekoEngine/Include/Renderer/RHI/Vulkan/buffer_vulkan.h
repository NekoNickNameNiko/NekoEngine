#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_buffer.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIBufferVulkan)

namespace RHI
{
    class BufferVulkan : public IBuffer
    {
            VkBuffer handle;
            VkDeviceMemory memory;
            void* mapped;

            class DeviceVulkan& device;
            BufferDesc& bufferDesc;
        public:

            explicit BufferVulkan(class DeviceVulkan& _device, ICommandPool* _commandPool, BufferDesc& _bufferDesc);
            ~BufferVulkan() override;

            void Update(const void* _data, size_t _size) override;

            VkBuffer& GetHandle() { return handle; }

            VkDeviceMemory& GetVulkanBufferMemory() { return memory; }

        private:

            void CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);

            void CopyBuffer(ICommandPool* _commandPool, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

            void CreateUniformBuffers();

            void CreateVertexBuffer(ICommandPool* _commandPool);

            void CreateIndexBuffer(ICommandPool* _commandPool);

            uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    };
} // namespace RHI
