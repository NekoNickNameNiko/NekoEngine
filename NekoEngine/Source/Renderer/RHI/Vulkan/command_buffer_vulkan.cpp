#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHICommandBufferVulkan)

void RHI::CommandBufferVulkan::SetScissor(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    //LOG(logTemp, LogRHICommandBufferVulkan, "Set Scissor ! x:", x, ", y:", y, ", width:", width, ", height:", height);
    VkRect2D scissor{};
    scissor.offset = { 0, 0 };
    scissor.extent = { width, height };

    vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
}

void RHI::CommandBufferVulkan::SetViewport(float x, float y, float width, float height, float minDepth, float maxDepth)
{
    //LOG(logTemp, LogRHICommandBufferVulkan, "Set viewport ! x:", x, ", y:", y, ", width:", width, ", height:", height, ", minDepth:", minDepth, ", maxDepth", maxDepth);
    VkViewport viewport{};
    viewport.x        = x;
    viewport.y        = y;
    viewport.width    = width;
    viewport.height   = height;
    viewport.minDepth = minDepth;
    viewport.maxDepth = maxDepth;
    vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
}

void RHI::CommandBufferVulkan::DrawIndex(uint32_t indexCount) { vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0, 0, 0); }

void RHI::CommandBufferVulkan::CreateCommandBuffer(IDevice* _device, ICommandPool* _commandPool)
{
    LOG(logTemp, LogRHICommandBufferVulkan, "Create CommandBuffer");
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool        = _commandPool->Get_API_Vulkan()->GetVulkanCommandPoolHandle();
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;

    if (vkAllocateCommandBuffers(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &allocInfo, &commandBuffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHICommandBufferVulkan, "failed to allocate command buffers!");
    }
}

void RHI::CommandBufferVulkan::DestroyCommandBuffer(IDevice* _device) {}

void RHI::CommandBufferVulkan::Begin()
{
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) { LOG(logFatal, LogRHICommandBufferVulkan, "failed to begin recording command buffer!"); }
}

void RHI::CommandBufferVulkan::End()
{
    if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) { LOG(logFatal, LogRHICommandBufferVulkan, "failed to record command buffer!"); }
}

void RHI::CommandBufferVulkan::Reset() { vkResetCommandBuffer(commandBuffer, 0); }
