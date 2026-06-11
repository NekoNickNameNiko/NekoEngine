#include <RHI/Vulkan/renderpass_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/framebuffer_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <stdexcept>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIRenderPassVulkan)

RHI::RenderPassVulkan::~RenderPassVulkan() {}

void RHI::RenderPassVulkan::BeginRenderPass(ICommandBuffer* commandBuffer, IFramebuffer* framebuffer, ISwapchain* swapchain)
{
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType             = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass        = renderPass;
    renderPassInfo.framebuffer       = framebuffer->Get_API_Vulkan()->GetVulkanFramebuffer();
    renderPassInfo.renderArea.offset = { 0, 0 };
    renderPassInfo.renderArea.extent = swapchain->Get_API_Vulkan()->GetVulkanSwapchainExtent();

    VkClearValue clearColor        = { { { 0.0f, 0.0f, 0.0f, 1.0f } } };
    renderPassInfo.clearValueCount = 1;
    renderPassInfo.pClearValues    = &clearColor;

    vkCmdBeginRenderPass(commandBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle(), &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
}

void RHI::RenderPassVulkan::EndRenderPass(ICommandBuffer* commandBuffer) { vkCmdEndRenderPass(commandBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle()); }

void RHI::RenderPassVulkan::CreateRenderPass(IDevice* _device, ISwapchain* _swapchain)
{ 
    LOG(logTemp, LogRHIRenderPassVulkan, "Create Render Pass !");
    // The loadOp and storeOp determine what to do with the data in the attachment before rendering and after rendering.
    // We have the following choices for loadOp:
    // VK_ATTACHMENT_LOAD_OP_LOAD: Preserve the existing contents of the attachment
    // VK_ATTACHMENT_LOAD_OP_CLEAR: Clear the values to a constant at the start
    // VK_ATTACHMENT_LOAD_OP_DONT_CARE: Existing contents are undefined;
    // storeOp:
    // VK_ATTACHMENT_STORE_OP_STORE: Rendered contents will be stored in memory and can be read later
    // VK_ATTACHMENT_STORE_OP_DONT_CARE : Contents of the framebuffer will be undefined after the rendering operation
    VkAttachmentDescription colorAttachment{};
    colorAttachment.format         = _swapchain->Get_API_Vulkan()->GetVulkanSwapchainImageFormat();
    colorAttachment.samples        = VK_SAMPLE_COUNT_1_BIT;
    colorAttachment.loadOp         = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachment.storeOp        = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachment.initialLayout  = VK_IMAGE_LAYOUT_UNDEFINED;
    colorAttachment.finalLayout    = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout     = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint    = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments    = &colorAttachmentRef;

    VkSubpassDependency dependency{};
    dependency.srcSubpass    = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass    = 0;
    dependency.srcStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask = 0;
    dependency.dstStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments    = &colorAttachment;
    renderPassInfo.subpassCount    = 1;
    renderPassInfo.pSubpasses      = &subpass;

    renderPassInfo.dependencyCount = 1;
    renderPassInfo.pDependencies   = &dependency;

    if (vkCreateRenderPass(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &renderPassInfo, nullptr, &renderPass) != VK_SUCCESS) { throw std::runtime_error("failed to create render pass!"); }
}

void RHI::RenderPassVulkan::DestroyRenderPass(IDevice* _device) { vkDestroyRenderPass(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), renderPass, nullptr); }
