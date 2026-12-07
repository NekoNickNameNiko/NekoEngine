#pragma once

#include <RHI/Include/i_queue.h>
#include <optional>

namespace RHI
{
    class QueueVulkan : IQueue
    {
            std::optional<uint32_t> m_queue;

        public:

            QueueVulkan() = default;
            ~QueueVulkan() = default;

            std::optional<uint32_t> GetQueue() const
            {
                return m_queue;
            }

            void SetQueue(uint32_t _queue)
            {
                m_queue = _queue;
            }
    };
} // namespace RHI
