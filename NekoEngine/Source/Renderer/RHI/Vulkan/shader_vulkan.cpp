#include <RHI/Vulkan/shader_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <stdexcept>
#include <fstream>

DEFINE_LOG_CATEGORY(LogRHIShaderVulkan)

RHI::ShaderVulkan::ShaderVulkan(DeviceVulkan& _device, const ShaderDesc& _desc)
    : device(_device), desc(_desc)
{

    std::vector<char> shaderCode = ReadFile(_desc.shaderPath);
    shaderModule = CreateShaderModule(shaderCode);
}

RHI::ShaderVulkan::~ShaderVulkan()
{
    LOG(logInfo, LogRHIShaderVulkan, "Shader module destroy");
    vkDestroyShaderModule(device.GetHandle(), shaderModule, nullptr);
}

std::vector<char> RHI::ShaderVulkan::ReadFile(const std::string& filename)
{
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open())
    {
        LOG(logFatal, LogRHIShaderVulkan, "failed to open file!");
    }

    size_t            fileSize = (size_t)file.tellg();
    std::vector<char> buffer(fileSize);

    file.seekg(0);
    file.read(buffer.data(), fileSize);

    file.close();

    return buffer;
}

VkShaderModule_T* RHI::ShaderVulkan::CreateShaderModule(const std::vector<char>& code)
{
    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size();
    createInfo.pCode    = reinterpret_cast<const uint32_t*>(code.data());

    VkShaderModule shaderModule = VK_NULL_HANDLE;
    if (vkCreateShaderModule(device.GetHandle(), &createInfo, nullptr, &shaderModule) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIShaderVulkan,"Failed to create shader module!");
    }

    return shaderModule;
}
