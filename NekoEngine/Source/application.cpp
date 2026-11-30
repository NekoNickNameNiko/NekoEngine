#include <application.h>
#include <Components/mesh_renderer.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIVulkan)
DEFINE_LOG_CATEGORY(LogApplication)

void Application::Run()
{
    InitWindow();
    MainLoop();
    Cleanup();
}

// TODO : Update to Render API version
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

    window = SDL_CreateWindow("SDL2 Vulkan", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_VULKAN | SDL_WINDOW_SHOWN /*| SDL_WINDOW_RESIZABLE*/);
    // window = SDL_CreateWindow("SDL2 OpenGL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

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
    LOG(logTemp, LogApplication, "Start Main loop");
    const std::vector<Vertex> vertices = {
        { { -0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f } }, { { 0.5f, -0.5f }, { 0.0f, 1.0f, 0.0f } }, { { 0.5f, 0.5f }, { 0.0f, 0.0f, 1.0f } }, { { -0.5f, 0.5f }, { 1.0f, 1.0f, 1.0f } }
    };

    const std::vector<uint16_t> indices = { 0, 1, 2, 2, 3, 0 };

    renderer.Init(window, RHI::RHI_API::Vulkan);

    // Init all resources
    //Mesh* mesh = renderer.CreateMesh(vertices, indices);
    //Material* M_default = renderer.CreateMaterial("Assets/Shaders/default.vert.spv", "Assets/Shaders/default.frag.spv", sizeof(UniformBufferObject));
    //MaterialInstance* MI_default = renderer.CreateMaterialInstance(*M_default);

    //MeshRenderer meshRenderer;
    //meshRenderer.SetMesh(mesh);
    //meshRenderer.SetMaterialInstance(MI_default);

    //renderer.CreateContext({ .materialInstance = MI_default, .mesh = &meshRenderer });

    renderer.Finalize();

    bool running = true;

    // Variables to create periodic event for FPS displaying
    double prevTime = 0.0;
    double crntTime = 0.0;
    double timeDiff{};
    // Keeps track of the amount of frames in timeDiff
    unsigned int counter = 0;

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

        static auto startTime = std::chrono::high_resolution_clock::now();

        auto currentTime = std::chrono::high_resolution_clock::now();
        float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

        crntTime = time;
        timeDiff = crntTime - prevTime;
        counter++;

        if (timeDiff >= 1.0 / 30.0)
        {
            // Creates new title
            std::string FPS = std::to_string((1.0 / timeDiff) * counter);
            std::string ms = std::to_string((timeDiff / counter) * 1000);
            std::string newTitle = FPS + "FPS / " + ms + "ms";

            SDL_SetWindowTitle((SDL_Window*)window, newTitle.c_str());

            // Resets times and counter
            prevTime = crntTime;
            counter = 0;
        }

        UniformBufferObject uboCamera{};

        uboCamera.model = Matrix4::CreateZRotationMatrix(time * (90.0f * PI / 180.0f));

        uboCamera.view = Matrix4::LookAt(Vector3(1.0f, 1.0f, 1.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, -1.0f));

        int width = 0, height = 0;
        SDL_GetWindowSize((SDL_Window*)window, &width, &height);
        uboCamera.proj = Matrix4::GetPerspectiveMatrix(width, height, 0.1f, 10.0f, 90.f);

        uboCamera.proj(1, 1) *= -1;

        renderer.UpdateUniformBuffers(&uboCamera, sizeof(uboCamera));

        renderer.DrawFrame();
    }

    renderer.WaitIdle();
    //renderer.DestroyMesh(mesh);
    //renderer.DestroyMaterialInstance(MI_default);
    //renderer.DestroyMaterial(M_default);

    SDL_DestroyWindow((SDL_Window*)window);
    SDL_Quit();
}
