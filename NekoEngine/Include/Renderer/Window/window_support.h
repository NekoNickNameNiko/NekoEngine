#pragma once
#include <cstdint>

namespace RHI
{
    enum class RHI_API;
}

namespace Window
{
    enum class WindowFlags : uint32_t
    {
        None              = 0,
        Fullscreen        = 1 << 0,
        FullscreenDesktop = 1 << 1,
        Borderless        = 1 << 2,
        Minimized         = 1 << 3,
        Maximized         = 1 << 4,
        Resizable         = 1 << 5,

        Shown  = 1 << 6,
        Hidden = 1 << 7,

        OpenGL = 1 << 8,
        Vulkan = 1 << 9,
    };

    inline WindowFlags operator|(WindowFlags left, WindowFlags right)
    {
        return static_cast<WindowFlags>(static_cast<uint32_t>(left) | static_cast<uint32_t>(right));
    }

    inline bool HasFlag(WindowFlags mask, WindowFlags flag)
    {
        return (static_cast<uint32_t>(mask) & static_cast<uint32_t>(flag)) != 0;
    }

    struct WindowParams
    {
            WindowFlags windowFlags = WindowFlags::None;
    };

    struct WindowDesc
    {
            std::string  title           = "NekoEngine";
            uint32_t     width           = 1280;
            uint32_t     height          = 720;
            bool         width_centered  = true;
            bool         height_centered = true;
            RHI::RHI_API context;
            WindowParams params;
    };
} // namespace Window
