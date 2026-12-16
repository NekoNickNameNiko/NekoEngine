#pragma once

#include <RHI/Include/i_uniform_buffer.h>
#include <RHI/Include/i_type.h>
#include <RHI/Include/rhi_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIUniformBufferVulkan)

struct VkBuffer_T;
struct VkDeviceMemory_T;

namespace RHI
{
    class UniformBufferVulkan : public IUniformBuffer
    {
            VkBuffer_T*       handle;
            VkDeviceMemory_T* memory;
            void*             mapped;

            class DeviceVulkan& device;
            size_t              dataSize;

        public:

            explicit UniformBufferVulkan(class DeviceVulkan& _device, const void* _data, size_t _size);
            ~UniformBufferVulkan() override;

            void Update(const void* _data, size_t _size) override;

            VkBuffer_T* GetHandle();

            size_t GetSize() const
            {
                return dataSize;
            }

        private:

            void     CreateBuffer(uint64_t _size, uint32_t _usage, uint32_t _properties, VkBuffer_T*& _buffer, VkDeviceMemory_T*& _bufferMemory);
            uint32_t FindMemoryType(uint32_t typeFilter, uint32_t properties);
    };
} // namespace RHI
