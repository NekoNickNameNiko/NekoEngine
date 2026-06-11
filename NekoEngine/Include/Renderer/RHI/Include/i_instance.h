#pragma once


namespace RHI
{
    class InstanceVulkan;

    class IInstance
    {
        public:

            virtual ~IInstance()           = default;
            virtual void CreateInstance(void* _window)  = 0;
            virtual void DestroyInstance() = 0;

            virtual InstanceVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
