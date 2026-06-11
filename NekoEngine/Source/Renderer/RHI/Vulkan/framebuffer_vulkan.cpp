#include <RHI/Vulkan/framebuffer_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/renderpass_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIFramebufferVulkan)

RHI::FramebufferVulkan::~FramebufferVulkan() {}

void RHI::FramebufferVulkan::CreateFrameBuffer(IDevice* _device, ISwapchain* _swapchain, IRenderPass* _renderpass, uint32_t imageIndex)
{
    LOG(logTemp, LogRHIFramebufferVulkan, "Creating framebuffer for image index ", imageIndex);
    VkImageView attachments[] = { _swapchain->Get_API_Vulkan()->GetRenderTarget(imageIndex)->imageView };

    VkFramebufferCreateInfo framebufferInfo{};
    framebufferInfo.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebufferInfo.renderPass      = _renderpass->Get_API_Vulkan()->GetVulkanRenderPassHandle();
    framebufferInfo.attachmentCount = 1;
    framebufferInfo.pAttachments    = attachments;
    framebufferInfo.width           = _swapchain->Get_API_Vulkan()->GetVulkanSwapchainExtent().width;
    framebufferInfo.height          = _swapchain->Get_API_Vulkan()->GetVulkanSwapchainExtent().height;
    framebufferInfo.layers          = 1;

    if (vkCreateFramebuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &framebufferInfo, nullptr, &framebuffer) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIFramebufferVulkan, "failed to create framebuffer!");
    }
}

void RHI::FramebufferVulkan::DestroyFrameBuffer(IDevice* _device) { vkDestroyFramebuffer(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), framebuffer, nullptr); }
