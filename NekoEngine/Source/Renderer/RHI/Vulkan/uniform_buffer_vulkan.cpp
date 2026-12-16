#include <RHI/Vulkan/uniform_buffer_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>
#include <RHI/Vulkan/vulkan_pch.h>

DEFINE_LOG_CATEGORY(LogRHIUniformBufferVulkan)

RHI::UniformBufferVulkan::UniformBufferVulkan(DeviceVulkan& _device, const void* _data, size_t _size) : device(_device), dataSize(_size)
{
    LOG(logTemp, LogRHIUniformBufferVulkan, "Create UniformBuffer Buffer!, Buffer Size : ", _size);

    CreateBuffer(_size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, handle, memory);

    vkMapMemory(device.GetHandle(), memory, 0, _size, 0, &mapped);
}

RHI::UniformBufferVulkan::~UniformBufferVulkan()
{
    LOG(logInfo, LogRHIUniformBufferVulkan, "Uniform buffer destroy");
    vkDestroyBuffer(device.GetHandle(), handle, nullptr);
    vkFreeMemory(device.GetHandle(), memory, nullptr);
}

void RHI::UniformBufferVulkan::Update(const void* _data, size_t _size)
{
    if (_size > dataSize)
    {
        LOG(logError, LogRHIUniformBufferVulkan, "Update size (", _size, ") exceeds buffer size (", dataSize, ")");
        return;
    }
    memcpy(mapped, _data, _size);
}

VkBuffer_T* RHI::UniformBufferVulkan::GetHandle()
{
    return handle;
}

void RHI::UniformBufferVulkan::CreateBuffer(uint64_t _size, uint32_t _usage, uint32_t _properties, VkBuffer_T*& _buffer, VkDeviceMemory_T*& _bufferMemory)
{
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType       = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size        = _size;
    bufferInfo.usage       = _usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(device.GetHandle(), &bufferInfo, nullptr, &_buffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIUniformBufferVulkan, "failed to create buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device.GetHandle(), _buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize  = memRequirements.size;
    allocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits, _properties);

    if (vkAllocateMemory(device.GetHandle(), &allocInfo, nullptr, &_bufferMemory) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIUniformBufferVulkan, "failed to allocate buffer memory!");
    }

    vkBindBufferMemory(device.GetHandle(), _buffer, _bufferMemory, 0);
}

uint32_t RHI::UniformBufferVulkan::FindMemoryType(uint32_t typeFilter, uint32_t properties)
{
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(device.GetPhysicalDeviceHandle(), &memProperties);

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
    {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }
    LOG(logFatal, LogRHIUniformBufferVulkan, "failed to find suitable memory type!");
    return -1;
}
