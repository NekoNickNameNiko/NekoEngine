#include <Window/window.h>
#include <Window/window_sdl.h>
#include <RHI/Include/i_type.h>

std::unique_ptr<Window::IWindow> Window::CreateNekoWindow(const WindowDesc& _windowDesc)
{
    return std::make_unique<SDLWindow>(_windowDesc);
}
