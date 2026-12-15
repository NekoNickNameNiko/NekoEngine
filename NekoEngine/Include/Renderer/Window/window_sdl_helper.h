#pragma once

#include <SDL.h>
#include <assert.h>
#include <Window/window_support.h>

namespace Window
{
    namespace Helper
    {
        inline SDL_WindowFlags ToSDL(WindowFlags mask)
        {
            assert(!(HasFlag(mask, WindowFlags::Shown) && HasFlag(mask, WindowFlags::Hidden))
                && "Shown and Hidden cannot be set at the same time");
            assert(!(HasFlag(mask, WindowFlags::Fullscreen) && HasFlag(mask, WindowFlags::FullscreenDesktop))
                && "Fullscreen and FullscreenDesktop are mutually exclusive");
            assert(!(HasFlag(mask, WindowFlags::OpenGL) && HasFlag(mask, WindowFlags::Vulkan))
                && "OpenGL and Vulkan are mutually exclusive");

            int32_t flags = 0;

            if (HasFlag(mask, WindowFlags::Fullscreen))
                flags |= SDL_WINDOW_FULLSCREEN;
            if (HasFlag(mask, WindowFlags::FullscreenDesktop))
                flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
            if (HasFlag(mask, WindowFlags::Borderless))
                flags |= SDL_WINDOW_BORDERLESS;
            if (HasFlag(mask, WindowFlags::Resizable))
                flags |= SDL_WINDOW_RESIZABLE;
            if (HasFlag(mask, WindowFlags::Minimized))
                flags |= SDL_WINDOW_MINIMIZED;
            if (HasFlag(mask, WindowFlags::Maximized))
                flags |= SDL_WINDOW_MAXIMIZED;
            if (HasFlag(mask, WindowFlags::Shown))
                flags |= SDL_WINDOW_SHOWN;
            if (HasFlag(mask, WindowFlags::Hidden))
                flags |= SDL_WINDOW_HIDDEN;
            if (HasFlag(mask, WindowFlags::OpenGL))
                flags |= SDL_WINDOW_OPENGL;
            if (HasFlag(mask, WindowFlags::Vulkan))
                flags |= SDL_WINDOW_VULKAN;

            return static_cast<SDL_WindowFlags>(flags);
        }
    } // namespace Helper
} // namespace Window
