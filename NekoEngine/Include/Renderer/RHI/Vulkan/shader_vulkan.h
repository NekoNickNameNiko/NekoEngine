#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_shader.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIShaderVulkan)

struct VkShaderModule_T;

namespace RHI
{
    class ShaderVulkan : public IShader
    {
            class DeviceVulkan&     device;
            VkShaderModule_T* shaderModule = nullptr;
            ShaderDesc        desc;

        public:

            ShaderVulkan(DeviceVulkan& _device, const ShaderDesc& _desc);
            ~ShaderVulkan() override;

            VkShaderModule_T* GetModule() const { return shaderModule; }
            ShaderStage        GetStage() const { return desc.stage; }
            const std::string& GetEntryPoint() const { return desc.entryPoint; }
        private:

            std::vector<char> ReadFile(const std::string& filename);

            VkShaderModule_T* CreateShaderModule(const std::vector<char>& code);
    };

} // namespace RHI
