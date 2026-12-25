#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_buffer.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIBufferVulkan)

struct VkBuffer_T;
struct VkDeviceMemory_T;

namespace RHI
{
    class ICommandPool;

    class BufferVulkan : public IBuffer
    {
            VkBuffer_T*       handle;
            VkDeviceMemory_T* memory;
            void*             mapped;

            class DeviceVulkan& device;
            BufferDesc         bufferDesc;

        public:

            explicit BufferVulkan(class DeviceVulkan& _device, ICommandPool* _commandPool,const BufferDesc& _bufferDesc);
            ~BufferVulkan() override;

            void Update(const void* _data, size_t _size) override;

            VkBuffer_T*       GetHandle();
            VkDeviceMemory_T* GetVulkanBufferMemory();
            uint64_t          GetSize() const;

        private:

            void     CreateBuffer(uint64_t size, uint32_t usage, uint32_t properties, VkBuffer_T*& buffer, VkDeviceMemory_T*& bufferMemory);
            void     CopyBuffer(ICommandPool* _commandPool, VkBuffer_T* srcBuffer, VkBuffer_T* dstBuffer, uint64_t size);
            void     CreateVertexBuffer(ICommandPool* _commandPool);
            void     CreateIndexBuffer(ICommandPool* _commandPool);
            void     CreateUniformBuffer();
            uint32_t FindMemoryType(uint32_t typeFilter, uint32_t properties);
    };
} // namespace RHI
