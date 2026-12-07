#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_command_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHICommandPoolVulkan)

struct VkCommandPool_T;

namespace RHI
{
    class CommandPoolVulkan : public ICommandPool
    {
            VkCommandPool_T* commandPool = nullptr;

            class DeviceVulkan& device;

        public:

            explicit CommandPoolVulkan(DeviceVulkan& _device);
            ~CommandPoolVulkan() override;

            void                                       Reset() override;
            std::unique_ptr<class RHI::ICommandBuffer> AllocateCommandBuffer() override;

            VkCommandPool_T* GetHandle() const
            {
                return commandPool;
            }
    };
} // namespace RHI
