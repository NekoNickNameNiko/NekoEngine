#include <RHI/Include/i_device.h>

#include <Window/window.h>
#include <RHI/Vulkan/device_vulkan.h>


std::unique_ptr<RHI::IDevice> RHI::CreateDevice(RHI_API _api, Window::IWindow* _window)
{
    switch (_api)
    {
        case RHI_API::Vulkan:
            return std::make_unique<DeviceVulkan>(window);
        case RHI_API::OpenGL:
            return std::make_unique<DeviceVulkan>(window);
        case RHI_API::None:
            return nullptr;
    }
    return nullptr;
}
