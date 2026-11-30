#include <RHI/Vulkan/shader_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <stdexcept>
#include <fstream>

DEFINE_LOG_CATEGORY(LogRHIShaderVulkan)

RHI::ShaderVulkan::ShaderVulkan(DeviceVulkan& _device, const char* _shaderPath, ShaderType _type)
    : device(_device)
{
    std::vector<char> shaderCode = ReadFile(_shaderPath);
    shaderModule = CreateShaderModule(shaderCode);

    shaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    if (_type == ShaderType::Vertex)
    {
        shaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
    }
    else if (_type == ShaderType::Fragment)
    {
        shaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    shaderStageInfo.module = shaderModule;
    shaderStageInfo.pName = "main";
}

RHI::ShaderVulkan::~ShaderVulkan()
{
    vkDestroyShaderModule(device.GetHandle(), shaderModule, nullptr);
}

std::vector<char> RHI::ShaderVulkan::ReadFile(const std::string& filename)
{
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open())
    {
        LOG(logFatal, LogRHIShaderVulkan,"failed to open file!")
    }

    size_t            fileSize = (size_t)file.tellg();
    std::vector<char> buffer(fileSize);

    file.seekg(0);
    file.read(buffer.data(), fileSize);

    file.close();

    return buffer;
}

VkShaderModule RHI::ShaderVulkan::CreateShaderModule(const std::vector<char>& code)
{
    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size();
    createInfo.pCode    = reinterpret_cast<const uint32_t*>(code.data());

    VkShaderModule shaderModule;
    if (vkCreateShaderModule(device.GetHandle(), &createInfo, nullptr, &shaderModule) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create shader module!");
    }

    return shaderModule;
}
