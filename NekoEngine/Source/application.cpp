#include <application.h>
#include <Components/mesh_renderer.h>
#include <Window/window.h>
#include <Logs/log.h>

// TODO
// Ressource Manager
// Time Manager
// Gameobject
// Components system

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
    Logger::LogBuffer::Init();
    Logger::EnableImmediateFlush(true);
    Logger::EnableFileWriting(false);
    Logger::EnableFileNameAndLine(false);

    Window::WindowDesc windowDesc{};
    windowDesc.title           = "SDL2_Window";
    windowDesc.height_centered = true;
    windowDesc.width_centered  = true;
    windowDesc.height          = HEIGHT;
    windowDesc.width           = WIDTH;
    windowDesc.context         = RHI::RHI_API::NK_VULKAN;
    windowDesc.params          = { .windowFlags = Window::WindowFlags::Vulkan | Window::WindowFlags::Shown | Window::WindowFlags::Resizable };

    window = Window::CreateNekoWindow(windowDesc);
}

void Application::MainLoop()
{
    using namespace Math;
    // test
    LOG(logTemp, LogApplication, "Start Main loop");
    const std::vector<RHI::Vertex> vertices = {
        { { -0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f } },
        { { 0.5f, -0.5f },  { 0.0f, 1.0f, 0.0f } },
        { { 0.5f, 0.5f },   { 0.0f, 0.0f, 1.0f } },
        { { -0.5f, 0.5f },  { 1.0f, 1.0f, 1.0f } }
    };

    const std::vector<uint16_t> indices = { 0, 1, 2, 2, 3, 0 };

    renderer.Init(window.get(), RHI::RHI_API::NK_VULKAN);

    // Init all resources
    Mesh* mesh = renderer.CreateMesh(vertices, indices);

    RHI::DescriptorBinding binding{};
    binding.binding = 0;
    binding.count   = 1;
    binding.type    = RHI::DescriptorType::NK_UNIFORM_BUFFER;
    binding.stages  = RHI::ShaderStage::NK_VERTEX;

    MaterialDesc matDesc{};
    matDesc.vertPath = "Assets/Shaders/default.vert.spv";
    matDesc.fragPath = "Assets/Shaders/default.frag.spv";
    matDesc.bindings.push_back(binding);
    matDesc.uniformBufferSize = sizeof(UniformBufferObject);

    Material*         M_default  = renderer.CreateMaterial(matDesc);
    MaterialInstance* MI_default = renderer.CreateMaterialInstance(*M_default);

    MeshRenderer meshRenderer;
    meshRenderer.SetMesh(mesh);
    meshRenderer.SetMaterialInstance(MI_default);

    Objet* obj = renderer.CreateContext({ .materialInstance = MI_default, .mesh = &meshRenderer });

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
        // TODO : Move to window
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
        }

        static auto startTime = std::chrono::high_resolution_clock::now();

        auto  currentTime = std::chrono::high_resolution_clock::now();
        float time        = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

        crntTime = time;
        timeDiff = crntTime - prevTime;
        counter++;

        if (timeDiff >= 1.0 / 30.0)
        {
            // Creates new title
            std::string FPS      = std::to_string((1.0 / timeDiff) * counter);
            std::string ms       = std::to_string((timeDiff / counter) * 1000);
            std::string newTitle = FPS + "FPS / " + ms + "ms";

            window->Rename(newTitle.c_str());

            // Resets times and counter
            prevTime = crntTime;
            counter  = 0;
        }

        int width  = 0;
        int height = 0;
        window->GetSize(&width, &height);
        UniformBufferObject uboCamera{};

        uboCamera.model = Matrix4::CreateZRotationMatrix(time * (90.0f * PI / 180.0f));
        obj->transform  = Matrix4::CreateZRotationMatrix(time * (90.0f * PI / 180.0f));
        uboCamera.view  = Matrix4::LookAt(Vector3(1.0f, 1.0f, 1.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f));
        uboCamera.proj  = Matrix4::GetPerspectiveMatrix(width, height, 0.1f, 10.0f, 90.f);
        uboCamera.proj(1, 1) *= -1;

        renderer.UpdateUniformBuffers(&uboCamera, sizeof(uboCamera));

        renderer.DrawFrame();
    }

    renderer.WaitIdle();
    renderer.DestroyMesh(mesh);
    renderer.DestroyMaterialInstance(MI_default);
    renderer.DestroyMaterial(M_default);
}

void Application::Cleanup()
{
    renderer.Shutdown();
    window.reset();
}
