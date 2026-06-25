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
    Logger::EnableImmediateFlush(true);
    Logger::EnableFileWriting(true);
    Logger::EnableFileNameAndLine(true);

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
    // test
    const std::vector<Vertex> vertices = {
        { { -0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f } },
        { { 0.5f, -0.5f },  { 0.0f, 1.0f, 0.0f } },
        { { 0.5f, 0.5f },   { 0.0f, 0.0f, 1.0f } },
        { { -0.5f, 0.5f },  { 1.0f, 1.0f, 1.0f } }
    };

    const std::vector<uint16_t> indices = { 0, 1, 2, 2, 3, 0 };


    renderer.Init(window, RHI::RHI_API::Vulkan);
    
    Mesh* mesh = renderer.CreateMesh(vertices, indices);
    Material* material = renderer.CreateMaterial("Assets/Shaders/default.vert.spv", "Assets/Shaders/default.frag.spv", sizeof(UniformBufferObject));

    bool running = true;

    // Main loop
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
    renderer.DestroyMesh(mesh);
    renderer.DestroyMaterial(material);

    SDL_DestroyWindow((SDL_Window*)window);
    SDL_Quit();
}
