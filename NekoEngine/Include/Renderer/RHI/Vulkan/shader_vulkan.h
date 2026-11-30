#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_shader.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIShaderVulkan)

namespace RHI
{
    class ShaderVulkan : public IShader
    {
            VkPipelineShaderStageCreateInfo shaderStageInfo;
            VkShaderModule                  shaderModule;

            class DeviceVulkan& device;

        public:

            explicit ShaderVulkan(class DeviceVulkan& _device, const char* _shaderPath, ShaderType _type);
            ~ShaderVulkan() override;

            VkPipelineShaderStageCreateInfo GetVulkanShaderStageInfo() const
            {
                return shaderStageInfo;
            }

            VkShaderModule GetVulkanShaderModule() const
            {
                return shaderModule;
            }

        private:

            std::vector<char> ReadFile(const std::string& filename);

            VkShaderModule CreateShaderModule(const std::vector<char>& code);
    };

} // namespace RHI
