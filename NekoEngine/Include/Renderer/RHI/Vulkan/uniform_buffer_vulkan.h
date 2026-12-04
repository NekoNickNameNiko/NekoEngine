#pragma once

#include <RHI/Include/i_uniform_buffer.h>
#include <RHI/Include/i_type.h>
#include <RHI/Include/rhi_pch.h>

struct VkBuffer_T;
struct VkDeviceMemory_T;

namespace RHI
{
    class UniformBufferVulkan : IUniformBuffer
    {
            VkBuffer_T*       handle;
            VkDeviceMemory_T* memory;
            void*             mapped;

            class DeviceVulkan& device;
            BufferDesc&         bufferDesc;

        public:

            explicit UniformBufferVulkan(class DeviceVulkan& _device, class ICommandPool* _commandPool, BufferDesc& _bufferDesc);
            ~UniformBufferVulkan() override;

            void Update(const void* _data, size_t _size) override;
    };
} // namespace RHI
