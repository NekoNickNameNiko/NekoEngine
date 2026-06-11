#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>

// TODO: SPLIT UNIFORM BUFFER AND VERTEX INDEX BUFFER

DEFINE_LOG_CATEGORY(LogRHIBufferVulkan)

RHI::BufferVulkan::~BufferVulkan() {}

void RHI::BufferVulkan::CreateBuffer(IDevice* _device, ICommandPool* _commandPool, BufferType _type, const void* _data, uint32_t _size)
{
    type = _type;
    if (_type == BufferType::VertexBuffer) { CreateVertexBuffer(_device, _commandPool, _data, _size); }
    else if (_type == BufferType::IndexBuffer) { CreateIndexBuffer(_device, _commandPool, _data, _size); }
    else if (_type == BufferType::UniformBuffer) { CreateUniformBuffers(_device, _size); }
}

void RHI::BufferVulkan::DestroyBuffer(IDevice* _device)
{
    vkDestroyBuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), handle, nullptr);
    vkFreeMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), memory, nullptr);
}

void RHI::BufferVulkan::Bind(ICommandBuffer* _commandBuffer)
{
    if (type == RHI::BufferType::VertexBuffer)
    {
        VkBuffer     buffers[] = { handle };
        VkDeviceSize offsets[] = { 0 };
        vkCmdBindVertexBuffers(_commandBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle(), 0, 1, buffers, offsets);
    }
    else if (type == RHI::BufferType::IndexBuffer) { vkCmdBindIndexBuffer(_commandBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle(), handle, 0, VK_INDEX_TYPE_UINT16); }
}

void RHI::BufferVulkan::Update(const void* _data, size_t _size) { memcpy(mapped, _data, _size); }

void RHI::BufferVulkan::CreateBuffer(IDevice* _device, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory)
{
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType       = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size        = size;
    bufferInfo.usage       = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &bufferInfo, nullptr, &buffer) != VK_SUCCESS) { LOG(logFatal, LogRHIBufferVulkan, "failed to create buffer!"); }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize  = memRequirements.size;
    allocInfo.memoryTypeIndex = FindMemoryType(_device, memRequirements.memoryTypeBits, properties);

    if (vkAllocateMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "failed to allocate buffer memory!");
    }

    vkBindBufferMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), buffer, bufferMemory, 0);
}

// VK_BUFFER_USAGE_TRANSFER_SRC_BIT: Buffer can be used as source in a memory transfer operation.
// VK_BUFFER_USAGE_TRANSFER_DST_BIT: Buffer can be used as destination in a memory transfer operation.
void RHI::BufferVulkan::CopyBuffer(IDevice* _device, ICommandPool* _commandPool, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size)
{
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool        = _commandPool->Get_API_Vulkan()->GetVulkanCommandPoolHandle();
    allocInfo.commandBufferCount = 1;

    VkCommandBuffer commandBuffer;
    vkAllocateCommandBuffers(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &allocInfo, &commandBuffer);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(commandBuffer, &beginInfo);

    VkBufferCopy copyRegion{};
    copyRegion.srcOffset = 0; // Optional
    copyRegion.dstOffset = 0; // Optional
    copyRegion.size      = size;
    vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo submitInfo{};
    submitInfo.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers    = &commandBuffer;

    vkQueueSubmit(_device->Get_API_Vulkan()->GetVulkanGraphicsQueueHandle(), 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(_device->Get_API_Vulkan()->GetVulkanGraphicsQueueHandle());

    // vkQueueWaitIdle(device->Get_API_Vulkan()->GetVulkanGraphicsQueueHandle()); Optional

    vkFreeCommandBuffers(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), _commandPool->Get_API_Vulkan()->GetVulkanCommandPoolHandle(), 1, &commandBuffer);
}

void RHI::BufferVulkan::CreateVertexBuffer(IDevice* _device, ICommandPool* _commandPool, const void* _data, uint32_t _size)
{
    LOG(logTemp, LogRHIBufferVulkan, "Create Vertex Buffer!");
    VkBuffer       stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    CreateBuffer(_device, _size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

    void* data;
    vkMapMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory, 0, _size, 0, &data);
    memcpy(data, _data, (size_t)_size);
    vkUnmapMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory);

    CreateBuffer(_device, _size, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, handle, memory);

    CopyBuffer(_device, _commandPool, stagingBuffer, handle, _size);
    vkFreeMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory, nullptr);
    vkDestroyBuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBuffer, nullptr);
}

void RHI::BufferVulkan::CreateIndexBuffer(IDevice* _device, ICommandPool* _commandPool, const void* _data, uint32_t _size)
{
    LOG(logTemp, LogRHIBufferVulkan, "Create Index Buffer!");
    VkBuffer       stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    CreateBuffer(_device, _size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);
    void* data;
    vkMapMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory, 0, _size, 0, &data);
    memcpy(data, _data, (size_t)_size);
    vkUnmapMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory);

    CreateBuffer(_device, _size, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, handle, memory);

    CopyBuffer(_device, _commandPool, stagingBuffer, handle, _size);

    vkDestroyBuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBuffer, nullptr);
    vkFreeMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), stagingBufferMemory, nullptr);
}

uint32_t RHI::BufferVulkan::FindMemoryType(IDevice* _device, uint32_t typeFilter, VkMemoryPropertyFlags properties)
{
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(_device->Get_API_Vulkan()->GetVulkanPhysicalDeviceHandle(), &memProperties);

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
    {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) { return i; }
    }
    LOG(logFatal, LogRHIBufferVulkan, "failed to find suitable memory type!");
    return -1;
}

void RHI::BufferVulkan::CreateUniformBuffers(IDevice* _device, uint32_t _size)
{
    LOG(logTemp, LogRHIBufferVulkan, "Create UniformBuffer Buffer!, Buffer Size : ", _size);
    VkDeviceSize bufferSize = _size;

    CreateBuffer(_device, bufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, handle, memory);

    vkMapMemory(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), memory, 0, bufferSize, 0, &mapped);
}
