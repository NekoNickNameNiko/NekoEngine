#include <RHI/Vulkan/render_target_vulkan.h>
#include <RHI/Vulkan/texture_view_vulkan.h>
#include <RHI/Vulkan/texture_vulkan.h>

RHI::RenderTargetVulkan::RenderTargetVulkan(DeviceVulkan& _device,const RenderTargetDesc& _desc) : device(_device), renderTargetDesc(_desc)
{
}

RHI::RenderTargetVulkan::~RenderTargetVulkan()
{
}

RHI::ITexture* RHI::RenderTargetVulkan::GetColorTexture(uint32_t _index) const
{
    return colorTextures[_index].get();
}

RHI::ITextureView* RHI::RenderTargetVulkan::GetColorView(uint32_t _index) const
{
    return colorViews[_index].get();
}

RHI::ITexture* RHI::RenderTargetVulkan::GetDepthTexture() const
{
    return depthTexture.get();
}

RHI::ITextureView* RHI::RenderTargetVulkan::GetDepthView() const
{
    return depthView.get();
}

uint32_t RHI::RenderTargetVulkan::Width() const
{
    return renderTargetDesc.width;
}

uint32_t RHI::RenderTargetVulkan::Height() const
{
    return renderTargetDesc.height;
}
