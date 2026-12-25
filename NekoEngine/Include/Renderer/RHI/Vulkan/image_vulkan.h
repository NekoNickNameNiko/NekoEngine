#pragma once

#include <RHI/Include/i_image.h>

namespace RHI
{
    struct ImageDesc
    {
            uint32_t width;
            uint32_t height;
            Format imageFormat;
    };

    class ImageVulkan : public IImage
    {
        


        Format imageFormat;

        public:

            explicit ImageVulkan();
            ~ImageVulkan() override;

            uint32_t GetWidth() const override;
            uint32_t GetHeight() const override;
            Format   GetFormat() const override;
    };
} // namespace RHI
