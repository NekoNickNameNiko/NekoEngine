#pragma once

#include <stdint.h>

namespace RHI
{
    class IDevice;
    class ISemaphore;
    class ISurface;

    enum class Result;

    class ISwapchain
    {
    public:
        virtual ~ISwapchain() = default;

        virtual Result AcquireNextImage(int _frameIndex) = 0;
        virtual Result Present() = 0;
        virtual Result Resize(uint32_t _width, uint32_t _height) = 0;

        virtual class ITexture* GetCurrentTexture() const = 0;
        virtual uint32_t GetFrameCount() const = 0;
        virtual int      GetCurrentFrame() const = 0;
        virtual uint32_t GetImageIndex() const = 0;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
    };
}; // namespace RHI
