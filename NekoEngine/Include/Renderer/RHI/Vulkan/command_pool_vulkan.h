#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_command_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogCommandPoolVulkan)

namespace RHI
{
    class CommandPoolVulkan : public ICommandPool
    {
            VkCommandPool commandPool;

        public:

            CommandPoolVulkan() = default;
            ~CommandPoolVulkan() override;
            void CreateCommandPool(IDevice* _device) override;
            void DestroyCommandPool(IDevice* _device) override;

            VkCommandPool& GetVulkanCommandPoolHandle() { return commandPool; }

            CommandPoolVulkan* Get_API_Vulkan() override { return this; }
    };
} // namespace RHI
