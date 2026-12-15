#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <stdexcept>
#include <memory>

DEFINE_LOG_CATEGORY(LogRHISurfaceVulkan)
using namespace RHI;

RHI::SurfaceVulkan::SurfaceVulkan(InstanceVulkan& _instance, void* _window)
    : instance(_instance)
{
    // TODO : Move to window::SDLWindow
    if (!static_cast<bool>(SDL_Vulkan_CreateSurface(static_cast<SDL_Window*>(_window), instance.GetVulkanInstanceHandle(), &surface)))
    {
        LOG(logFatal, LogRHISurfaceVulkan, "failed to create window surface !");
    }
    LOG(logInfo, LogRHISurfaceVulkan, "success to create window surface");
}

RHI::SurfaceVulkan::~SurfaceVulkan()
{
    LOG(logInfo, LogRHISurfaceVulkan, "Window Surface destroy");
    vkDestroySurfaceKHR(instance.GetVulkanInstanceHandle(), surface, nullptr);
}
