#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_shader.h>

namespace RHI
{
    class ShaderVulkan : public IShader
    {
            VkPipelineShaderStageCreateInfo shaderStageInfo;
            VkShaderModule                  shaderModule;

        public:

            ~ShaderVulkan() override;

            void CreateShader(IDevice* _device, const char* _shaderPath, ShaderType) override;

            void DestroyShader(IDevice* _device) override;

            ShaderVulkan* Get_API_Vulkan() override { return this; }

            VkPipelineShaderStageCreateInfo GetVulkanShaderStageInfo() const { return shaderStageInfo; }

            VkShaderModule GetVulkanShaderModule() const { return shaderModule; }

        private:

            std::vector<char> ReadFile(const std::string& filename);

            VkShaderModule CreateShaderModule(IDevice* _device, const std::vector<char>& code);
    };

} // namespace RHI
