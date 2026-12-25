#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Include/i_type.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIBufferVulkan)

RHI::BufferVulkan::BufferVulkan(DeviceVulkan& _device, ICommandPool* _commandPool,const BufferDesc& _bufferDesc) : device(_device), bufferDesc(_bufferDesc)
{
    if (bufferDesc.initialData != nullptr && bufferDesc.initialDataSize == 0)
        bufferDesc.initialDataSize = bufferDesc.size;
    if (bufferDesc.initialData == nullptr && bufferDesc.initialDataSize > 0)
    {
        LOG(logError, LogRHIBufferVulkan, "initialDataSize > 0 but initialData is null");
        return;
    }
    if (bufferDesc.initialData != nullptr && bufferDesc.initialDataSize > bufferDesc.size)
    {
        LOG(logError, LogRHIBufferVulkan, "initialDataSize (", bufferDesc.initialDataSize, ") > size (", bufferDesc.size, ")");
        return;
    }

    if (HasFlag(bufferDesc.usage, BufferUsage::NK_VERTEX))
        CreateVertexBuffer(_commandPool);
    else if (HasFlag(bufferDesc.usage, BufferUsage::NK_INDEX))
        CreateIndexBuffer(_commandPool);
    else if (HasFlag(bufferDesc.usage, BufferUsage::NK_UNIFORM))
        CreateUniformBuffer();
    else
        LOG(logError, LogRHIBufferVulkan, "Trying to create an unsupported buffer type!");

    if (bufferDesc.persistentMap)
    {
        if (HasFlag(bufferDesc.memory, MemoryProperty::NK_HOST_VISIBLE))
        {
            vkMapMemory(device.GetHandle(), memory, 0, bufferDesc.size, 0, &mapped);
        }
        else
        {
            LOG(logError, LogRHIBufferVulkan, "persistentMap=true requires HostVisible memory");
        }
    }
}

RHI::BufferVulkan::~BufferVulkan()
{
    LOG(logInfo, LogRHIBufferVulkan, " buffer destroy");
    if (bufferDesc.persistentMap && mapped != nullptr)
        vkUnmapMemory(device.GetHandle(), memory);
    vkDestroyBuffer(device.GetHandle(), handle, nullptr);
    vkFreeMemory(device.GetHandle(), memory, nullptr);
}

void RHI::BufferVulkan::Update(const void* _data, size_t _size)
{
    if (mapped == nullptr)
    {
        LOG(logError, LogRHIBufferVulkan, "Update called on a non-persistent-mapped buffer");
        return;
    }
    if (_size > bufferDesc.size)
    {
        LOG(logError, LogRHIBufferVulkan, "Update size exceeds buffer size");
        return;
    }
    memcpy(mapped, _data, _size);
}

VkBuffer_T* RHI::BufferVulkan::GetHandle()
{
    return handle;
}

VkDeviceMemory_T* RHI::BufferVulkan::GetVulkanBufferMemory()
{
    return memory;
}

uint64_t RHI::BufferVulkan::GetSize() const
{
    return bufferDesc.size;
}

void RHI::BufferVulkan::CreateBuffer(uint64_t size, uint32_t usage, uint32_t properties, VkBuffer_T*& buffer, VkDeviceMemory_T*& bufferMemory)
{
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType       = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size        = size;
    bufferInfo.usage       = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(device.GetHandle(), &bufferInfo, nullptr, &buffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "failed to create buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device.GetHandle(), buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize  = memRequirements.size;
    allocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits, properties);

    if (vkAllocateMemory(device.GetHandle(), &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "failed to allocate buffer memory!");
    }

    if (vkBindBufferMemory(device.GetHandle(), buffer, bufferMemory, 0) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "Binding buffer memory fail!");
    }
}

// VK_BUFFER_USAGE_TRANSFER_SRC_BIT: Buffer can be used as source in a memory transfer operation.
// VK_BUFFER_USAGE_TRANSFER_DST_BIT: Buffer can be used as destination in a memory transfer operation.
void RHI::BufferVulkan::CopyBuffer(ICommandPool* _commandPool, VkBuffer_T* _srcBuffer, VkBuffer_T* _dstBuffer, uint64_t _size)
{
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool        = Helper::As<CommandPoolVulkan>(_commandPool)->GetHandle();
    allocInfo.commandBufferCount = 1;

    VkCommandBuffer commandBuffer;
    vkAllocateCommandBuffers(device.GetHandle(), &allocInfo, &commandBuffer);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(commandBuffer, &beginInfo);

    VkBufferCopy copyRegion{};
    copyRegion.srcOffset = 0; // Optional
    copyRegion.dstOffset = 0; // Optional
    copyRegion.size      = _size;
    vkCmdCopyBuffer(commandBuffer, _srcBuffer, _dstBuffer, 1, &copyRegion);

    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo submitInfo{};
    submitInfo.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers    = &commandBuffer;

    vkQueueSubmit(device.GetGraphicsQueueHandle(), 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(device.GetGraphicsQueueHandle());

    // vkQueueWaitIdle(device->Get_API_Vulkan()->GetVulkanGraphicsQueueHandle()); Optional

    vkFreeCommandBuffers(device.GetHandle(), Helper::As<CommandPoolVulkan>(_commandPool)->GetHandle(), 1, &commandBuffer);
}

void RHI::BufferVulkan::CreateVertexBuffer(ICommandPool* _commandPool)
{
    LOG(logTemp, LogRHIBufferVulkan, "Create Vertex Buffer!");
    VkBuffer       stagingBuffer       = VK_NULL_HANDLE;
    VkDeviceMemory stagingBufferMemory = VK_NULL_HANDLE;
    CreateBuffer(bufferDesc.size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

    void* data;
    if (vkMapMemory(device.GetHandle(), stagingBufferMemory, 0, bufferDesc.size, 0, &data) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "Memory Mapping fail!");
    }
    memcpy(data, bufferDesc.initialData, (size_t)bufferDesc.size);
    vkUnmapMemory(device.GetHandle(), stagingBufferMemory);

    CreateBuffer(bufferDesc.size, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, handle, memory);

    CopyBuffer(_commandPool, stagingBuffer, handle, bufferDesc.size);
    vkFreeMemory(device.GetHandle(), stagingBufferMemory, nullptr);
    vkDestroyBuffer(device.GetHandle(), stagingBuffer, nullptr);
}

void RHI::BufferVulkan::CreateIndexBuffer(ICommandPool* _commandPool)
{
    LOG(logTemp, LogRHIBufferVulkan, "Create Index Buffer!");
    VkBuffer       stagingBuffer       = VK_NULL_HANDLE;
    VkDeviceMemory stagingBufferMemory = VK_NULL_HANDLE;
    CreateBuffer(bufferDesc.size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);
    void* data;
    if (vkMapMemory(device.GetHandle(), stagingBufferMemory, 0, bufferDesc.size, 0, &data) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIBufferVulkan, "Memory Mapping fail!");
    }
    memcpy(data, bufferDesc.initialData, (size_t)bufferDesc.size);
    vkUnmapMemory(device.GetHandle(), stagingBufferMemory);

    CreateBuffer(bufferDesc.size, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, handle, memory);

    CopyBuffer(_commandPool, stagingBuffer, handle, bufferDesc.size);

    vkDestroyBuffer(device.GetHandle(), stagingBuffer, nullptr);
    vkFreeMemory(device.GetHandle(), stagingBufferMemory, nullptr);
}

void RHI::BufferVulkan::CreateUniformBuffer()
{
    LOG(logTemp, LogRHIBufferVulkan, "Create UniformBuffer Buffer!, Buffer Size : ", bufferDesc.size);

    CreateBuffer(bufferDesc.size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, handle, memory);
}

uint32_t RHI::BufferVulkan::FindMemoryType(uint32_t typeFilter, uint32_t properties)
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
    LOG(logFatal, LogRHIBufferVulkan, "failed to find suitable memory type!");
    return -1;
}