#pragma once

#include <RHI/Include/i_type.h>

namespace RHI
{
    class IImage
    {
        public:

            virtual ~IImage() = default;

            virtual uint32_t GetWidth() const  = 0;
            virtual uint32_t GetHeight() const = 0;
            virtual Format   GetFormat() const = 0;
    };
} // namespace RHI
