#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <stdexcept>
#include <memory>

DEFINE_LOG_CATEGORY(LogSurfaceVulkan)
using namespace RHI;

RHI::SurfaceVulkan::SurfaceVulkan(InstanceVulkan& _instance, void* _window)
    : instance(_instance)
{
    // TODO : Move to window::SDLWindow
    if (!(bool)SDL_Vulkan_CreateSurface(static_cast<SDL_Window*>(_window), instance.GetVulkanInstanceHandle(), &surface))
    {
        LOG(logFatal, LogSurfaceVulkan, "failed to create window surface !")
    }
    LOG(logInfo, LogSurfaceVulkan, "success to create window surface")
}

RHI::SurfaceVulkan::~SurfaceVulkan()
{
    vkDestroySurfaceKHR(instance.GetVulkanInstanceHandle(), surface, nullptr);
    LOG(logInfo, LogSurfaceVulkan, "success to destroy window surface")
}
