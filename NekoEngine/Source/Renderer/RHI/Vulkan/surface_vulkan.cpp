#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/instance_vulkan.h>
#include <stdexcept>

using namespace RHI;

RHI::SurfaceVulkan::~SurfaceVulkan() {}

void RHI::SurfaceVulkan::CreateSurface(IInstance* _instance, void* _window)
{
    if (!SDL_Vulkan_CreateSurface(static_cast<SDL_Window*>(_window), _instance->Get_API_Vulkan()->GetVulkanInstanceHandle(), &surface))
    {
        throw std::runtime_error("failed to create window surface!");
    }
}

void RHI::SurfaceVulkan::DestroySurface(IInstance* _instance) { vkDestroySurfaceKHR(_instance->Get_API_Vulkan()->GetVulkanInstanceHandle(), surface, nullptr); }
