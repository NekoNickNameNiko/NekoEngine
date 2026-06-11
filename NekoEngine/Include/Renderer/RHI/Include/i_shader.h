#pragma once

namespace RHI
{
    class ShaderVulkan;
    class IDevice;

    enum class ShaderType
    {
        Vertex,
        Fragment,
        Undefined
    };
    class IShader
    {

        public:

            virtual ~IShader() = default;

            virtual void CreateShader(IDevice* _device, const char* _shaderPath, ShaderType) = 0;
            virtual void DestroyShader(IDevice* _device)                                     = 0;

            virtual ShaderVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
