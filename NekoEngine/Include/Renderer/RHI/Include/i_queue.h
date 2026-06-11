#pragma once

namespace RHI
{
    class QueueVulkan;

    class IQueue
    {
        public:

            virtual ~IQueue() = default;

            virtual QueueVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
