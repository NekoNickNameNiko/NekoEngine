#pragma once

namespace RHI
{
    class IBuffer
    {
        public:

            virtual ~IBuffer() = default;

            virtual void Update(const void* _data, size_t _size) = 0;
    };
} // namespace RHI
