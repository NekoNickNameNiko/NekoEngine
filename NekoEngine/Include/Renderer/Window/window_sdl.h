#pragma once

#include <Window/window.h>
#include <Logs/log_macro.h>

DECLARE_LOG_CATEGORY_EXTERN(LogSDLWindow)

struct SDL_Window;

namespace Window
{
    class SDLWindow : public IWindow
    {
            SDL_Window* window;
            WindowDesc  windowDesc;

        public:

            explicit SDLWindow(const WindowDesc& _windowDesc);
            ~SDLWindow() override;

            void Rename(const char* _newName) override;
            void* GetHandle()
            {
                return window;
            };
            void GetSize(int* _width, int* _height) override;
    };
} // namespace Window
