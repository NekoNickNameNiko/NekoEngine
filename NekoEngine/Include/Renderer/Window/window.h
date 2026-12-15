#pragma once

#include <memory>
#include <string>
#include <Window/window_support.h>

namespace Window
{
    class IWindow
    {
        public:

            virtual ~IWindow() = default;

            virtual void Rename(const char* _newName) = 0;
            virtual void* GetHandle() = 0;
            virtual void GetSize(int* _width, int* _height) = 0;
    };

    std::unique_ptr<IWindow> CreateNekoWindow(const WindowDesc& _windowDesc);
} // namespace Window
