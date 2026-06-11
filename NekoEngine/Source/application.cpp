#include <application.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIVulkan)
DEFINE_LOG_CATEGORY(LogApplication)

void Application::Run()
{
    InitWindow();
    MainLoop();
    Cleanup();
}

void Application::InitWindow()
{
    Loggers::EnableImmediateFlush(true);
    Loggers::EnableFileWriting(true);

    // SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        LOG(logFatal, LogApplication, "SDL_Init failed: ", SDL_GetError());
        return;
    }

    window = SDL_CreateWindow("SDL2 Vulkan", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_VULKAN | SDL_WINDOW_SHOWN);

    if (!window)
    {
        LOG(logFatal, LogApplication, "Failed to create window: ", SDL_GetError());
        SDL_Quit();
        return;
    }

    SDL_SetWindowData((SDL_Window*)window, "app", this);
    if (volkInitialize() != VK_SUCCESS)
    {
        LOG(logFatal, LogApplication, "Failed to initialize volk");
        return;
    }
}

void Application::MainLoop()
{
    renderer.Init(window, RHI::RHI_API::Vulkan);
    // Boucle principale
    bool running = true;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
        }
        renderer.DrawFrame();
    }

    renderer.WaitIdle();

    SDL_DestroyWindow((SDL_Window*)window);
    SDL_Quit();
}
