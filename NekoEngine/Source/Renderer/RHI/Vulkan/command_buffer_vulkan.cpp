#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/texture_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>
#include <RHI/Vulkan/texture_view_vulkan.h>

DEFINE_LOG_CATEGORY(LogRHICommandBufferVulkan)

RHI::CommandBufferVulkan::CommandBufferVulkan(DeviceVulkan& _device, class CommandPoolVulkan& _commandPool)
{
    LOG(logTemp, LogRHICommandBufferVulkan, "Create CommandBuffer");
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool        = _commandPool.GetHandle();
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;

    if (vkAllocateCommandBuffers(_device.GetHandle(), &allocInfo, &commandBuffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHICommandBufferVulkan, "failed to allocate command buffers!");
    }
}

void RHI::CommandBufferVulkan::Begin()
{
    pipeline          = nullptr;
    constantPushSize  = 0;
    constantPushDirty = false;

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHICommandBufferVulkan, "failed to begin recording command buffer!");
    }
}

void RHI::CommandBufferVulkan::End()
{
    if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHICommandBufferVulkan, "failed to record command buffer!");
    }
}

void RHI::CommandBufferVulkan::Reset()
{
    vkResetCommandBuffer(commandBuffer, 0);
}

void RHI::CommandBufferVulkan::BindVertexBuffer(IBuffer* _buffer, uint32_t _slot, uint64_t _offset)
{
    VkBuffer     buffer = static_cast<BufferVulkan*>(_buffer)->GetHandle();
    VkDeviceSize off    = _offset;
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, &buffer, &off);
}

void RHI::CommandBufferVulkan::BindIndexBuffer(IBuffer* _buffer, IndexType _type, uint64_t _offset)
{
    VkIndexType typeSize[2] = { VK_INDEX_TYPE_UINT16, VK_INDEX_TYPE_UINT32 };

    VkBuffer buffer = static_cast<BufferVulkan*>(_buffer)->GetHandle();
    vkCmdBindIndexBuffer(commandBuffer, buffer, 0, typeSize[static_cast<int>(_type)]);
}

void RHI::CommandBufferVulkan::BindDescriptorSet(IDescriptorSet* _set, IPipeline* _pipeline, uint32_t _setIndex)
{
    DescriptorSetVulkan* descSet  = Helper::As<DescriptorSetVulkan>(_set);
    PipelineVulkan*      pipeline = Helper::As<PipelineVulkan>(_pipeline);

    vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline->GetLayout(), 0, 1, &descSet->GetHandle(), 0, nullptr);
}

void RHI::CommandBufferVulkan::BindPipeline(IPipeline* _pipeline)
{
    pipeline          = Helper::As<PipelineVulkan>(_pipeline);
    constantPushDirty = (constantPushSize > 0);

    VkPipeline graphicsPipeline = pipeline->GetGraphics();
    vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline);
}

void RHI::CommandBufferVulkan::SetViewport(const RHI::Viewport& _viewport)
{
    // LOG(logTemp, LogRHICommandBufferVulkan, "Set viewport ! x:", x, ", y:", y, ", width:", width, ", height:", height, ", minDepth:", minDepth, ", maxDepth", maxDepth);
    VkViewport viewport{};
    viewport.x        = _viewport.x;
    viewport.y        = _viewport.y;
    viewport.width    = _viewport.width;
    viewport.height   = _viewport.height;
    viewport.minDepth = _viewport.minDepth;
    viewport.maxDepth = _viewport.maxDepth;
    vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
}

void RHI::CommandBufferVulkan::SetScissor(const RHI::Rect& _rect)
{
    // LOG(logTemp, LogRHICommandBufferVulkan, "Set Scissor ! x:", _rect.x, ", y:", _rect.y, ", width:", _rect.width, ", height:", _rect.height);
    VkRect2D scissor{};
    scissor.offset = { 0, 0 };
    scissor.extent = { _rect.width, _rect.height };

    vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
}

void RHI::CommandBufferVulkan::SetPushConstants(const void* _data, uint32_t _size)
{
    assert(_size <= kMaxPushSize);
    memcpy(m_pushData, _data, _size);
    constantPushSize  = _size;
    constantPushDirty = true;
}

void RHI::CommandBufferVulkan::Draw(uint32_t _vertexCount, uint32_t _instanceCount)
{
    FlushState();
    vkCmdDraw(commandBuffer, _vertexCount, _instanceCount, 0, 0);
}

void RHI::CommandBufferVulkan::DrawIndexed(uint32_t _indexCount, uint32_t _instanceCount)
{
    FlushState();
    vkCmdDrawIndexed(commandBuffer, _indexCount, _instanceCount, 0, 0, 0);
}

void RHI::CommandBufferVulkan::FlushState()
{
    if (constantPushDirty)
    {
        vkCmdPushConstants(commandBuffer, pipeline->GetLayout(), Helper::ToVK(pipeline->GetShaderStages()), 0, constantPushSize, &m_pushData);
        constantPushDirty = false;
    }
}

void RHI::CommandBufferVulkan::BeginRendering(const RenderingDesc& desc)
{
    std::vector<VkRenderingAttachmentInfo> colors;
    for (auto& c : desc.colors)
    {
        VkRenderingAttachmentInfo a{};
        a.sType            = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        a.imageView        = Helper::As<TextureViewVulkan>(c.target)->GetHandle();
        a.imageLayout      = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        a.loadOp           = VK_ATTACHMENT_LOAD_OP_CLEAR; // TODO : Use personal format
        a.storeOp          = VK_ATTACHMENT_STORE_OP_STORE;
        a.clearValue.color = {
            { c.clear[0], c.clear[1], c.clear[2], c.clear[3] }
        };
        colors.push_back(a);
    }

    VkRenderingInfo info{};
    info.sType      = VK_STRUCTURE_TYPE_RENDERING_INFO;
    info.renderArea = {
        { 0,          0           },
        { desc.width, desc.height }
    };
    info.layerCount           = 1;
    info.colorAttachmentCount = static_cast<uint32_t>(colors.size());
    info.pColorAttachments    = colors.data();

    vkCmdBeginRendering(commandBuffer, &info);
}

void RHI::CommandBufferVulkan::EndRendering()
{
    vkCmdEndRendering(commandBuffer);
}

void RHI::CommandBufferVulkan::TransitionTexture(ITexture* tex, ResourceState from, ResourceState to)
{
    TextureVulkan* texture = Helper::As<TextureVulkan>(tex);

    VkImageMemoryBarrier2 b{};
    b.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    b.image               = texture->GetHandle();
    b.oldLayout           = Helper::ToVkLayout(from);
    b.newLayout           = Helper::ToVkLayout(to);
    b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.subresourceRange    = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    if (from == ResourceState::NK_UNDEFINED && to == ResourceState::NK_COLOR_ATTACHMENT)
    {
        b.srcStageMask  = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT;
        b.srcAccessMask = 0;
        b.dstStageMask  = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        b.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    }
    else if (from == ResourceState::NK_COLOR_ATTACHMENT && to == ResourceState::NK_PRESENT)
    {
        b.srcStageMask  = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        b.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        b.dstStageMask  = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
        b.dstAccessMask = 0;
    }
    else
    {
        LOG(logWarning, LogRHICommandBufferVulkan, "Undefined transition, from : ", from, " to : ", to);
    }

    VkDependencyInfo dep{};
    dep.sType                   = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
    dep.imageMemoryBarrierCount = 1;
    dep.pImageMemoryBarriers    = &b;
    vkCmdPipelineBarrier2(commandBuffer, &dep);
}
