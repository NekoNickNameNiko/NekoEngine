#pragma once

namespace RHI
{
    class IDevice;
    class ICommandPool;
    class ICommandBuffer;

    class IBuffer
    {
        public:

            virtual ~IBuffer() = default;

            // TODO : Move it to Uniform Buffer
            virtual void Update(const void* _data, size_t _size) = 0;
    };
} // namespace RHI
