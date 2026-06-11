#pragma once

namespace RHI
{
    class SurfaceVulkan;
    class IInstance;

    class ISurface
    {
        public:

            virtual ~ISurface() = default;
            virtual void CreateSurface(IInstance* _instance, void* _window) = 0;
            virtual void DestroySurface(IInstance* _instance) = 0;

            virtual SurfaceVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
