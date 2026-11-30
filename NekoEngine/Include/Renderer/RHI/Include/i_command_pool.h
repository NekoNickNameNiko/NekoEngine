#pragma once

namespace RHI
{
    class ICommandPool
    {
        public:
            virtual ~ICommandPool() = default;

            virtual void Reset() = 0;
            virtual std::unique_ptr<class ICommandBuffer> AllocateCommandBuffer() = 0;
    };
} // namespace RHI
