#pragma once

#include <RHI/Include/i_type.h>

namespace RHI
{
    class ITexture;
    class ITextureView;

    class IRenderTarget
    {
        public:

            virtual ~IRenderTarget() = default;

            virtual ITexture*     GetColorTexture(uint32_t _index = 0) const = 0;
            virtual ITextureView* GetColorView(uint32_t _index = 0) const    = 0;
            virtual ITexture*     GetDepthTexture() const                    = 0;
            virtual ITextureView* GetDepthView() const                       = 0;

            virtual uint32_t Width() const  = 0;
            virtual uint32_t Height() const = 0;
    };
}