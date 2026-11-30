#pragma once
#include <RHI/Include/i_type.h>

namespace RHI
{
    class ITexture
    {
        public:

            virtual ~ITexture()                = default;
            virtual uint32_t Width() const     = 0;
            virtual uint32_t Height() const    = 0;
            virtual Format   GetFormat() const = 0;
    };
} // namespace RHI
