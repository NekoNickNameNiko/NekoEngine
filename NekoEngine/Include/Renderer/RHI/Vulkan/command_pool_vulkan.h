#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_command_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogCommandPoolVulkan)

namespace RHI
{
    class CommandPoolVulkan : public ICommandPool
    {
            VkCommandPool commandPool = VK_NULL_HANDLE;

            class DeviceVulkan& device;
        public:

            explicit CommandPoolVulkan(DeviceVulkan& _device);
            ~CommandPoolVulkan() override;

            void Reset() override;
            std::unique_ptr<class RHI::ICommandBuffer> AllocateCommandBuffer() override;

            VkCommandPool GetHandle() const { return commandPool; }
    };
} // namespace RHI
