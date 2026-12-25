#pragma once
#include <RHI/Include/i_type.h>

namespace RHI
{
    class ITexture
    {
        public:

            virtual ~ITexture() = default;

            virtual TextureType GetType() const     = 0;
            virtual Format      GetFormat() const   = 0;
            virtual uint32_t    Width() const       = 0;
            virtual uint32_t    Height() const      = 0;
            virtual uint32_t    Depth() const       = 0;
            virtual uint32_t    MipLevels() const   = 0;
            virtual uint32_t    ArrayLayers() const = 0;
            virtual uint32_t    SampleCount() const = 0;

            // View "full range" créée à la construction, owned par ITexture
            virtual ITextureView* GetDefaultView() = 0;
    };
} // namespace RHI
