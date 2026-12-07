#include <Window/window_sdl.h>
#include <Window/window_sdl_helper.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogSDLWindow)

Window::SDLWindow::SDLWindow(const WindowDesc& _windowDesc)
    : windowDesc(_windowDesc)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        LOG(logFatal, LogSDLWindow, "SDL_Init failed: ", SDL_GetError());
        return;
    }
    SDL_WindowFlags windowFlag = Helper::ToSDL(windowDesc.params.windowFlags);
    window = SDL_CreateWindow(
        windowDesc.title.c_str(), 
        windowDesc.width_centered ? SDL_WINDOWPOS_CENTERED : SDL_WINDOWPOS_UNDEFINED,
        windowDesc.height_centered ? SDL_WINDOWPOS_CENTERED : SDL_WINDOWPOS_UNDEFINED,
        windowDesc.width, 
        windowDesc.height, 
        windowFlag);

    if (!window)
    {
        LOG(logFatal, LogSDLWindow, "Failed to create window: ", SDL_GetError());
        SDL_Quit();
        return;
    }

    SDL_SetWindowData(window, "app", this);
}

Window::SDLWindow::~SDLWindow()
{
    LOG(logInfo, LogSDLWindow, "SDL_Window destroy");
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Window::SDLWindow::Rename(const char* _newName)
{
    SDL_SetWindowTitle(window, _newName);
}

void Window::SDLWindow::GetSize(int* _width, int* _height)
{
    SDL_GetWindowSize(window, _width, _height);
}
