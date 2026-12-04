#include <RHI/Vulkan/uniform_buffer_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>

RHI::UniformBufferVulkan::UniformBufferVulkan(DeviceVulkan& _device, ICommandPool* _commandPool, BufferDesc& _bufferDesc) : device(_device), bufferDesc(_bufferDesc)
{
}

RHI::UniformBufferVulkan::~UniformBufferVulkan()
{
}

void RHI::UniformBufferVulkan::Update(const void* _data, size_t _size)
{
}
