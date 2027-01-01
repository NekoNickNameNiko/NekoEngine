#include <application.h>
#include <Components/mesh_renderer.h>
#include <Window/window.h>

#include <Logs/log.h>

// TODO
// Ressource Manager
// Gameobject
// Components system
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
    Logger::EnableFileNameAndLine(true);
    Logger::EnableTimeOnEveryLog(false);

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
    resourceManager = std::make_unique<ResourceManager>(renderer); // Define the resource manager after the renderer is initialized
    // Init all resources
    ResourceHandle<Mesh> meshHandle = resourceManager->LoadMesh("Assets/Meshes/default.obj");
    Mesh* mesh = resourceManager->GetMesh(meshHandle);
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

    std::unique_ptr<Material>         M_default  = renderer.CreateMaterial(matDesc);
    std::unique_ptr<MaterialInstance> MI_default = renderer.CreateMaterialInstance(*M_default);

    MeshRenderer meshRenderer;
    meshRenderer.SetMesh(mesh);
    meshRenderer.SetMaterialInstance(MI_default.get());

    Objet* obj = renderer.CreateContext({ MI_default.get(), &meshRenderer });

    renderer.Finalize();

    bool running = true;

    double timeDiff        = 1.0; // Update every second
    double timeAccumulator = 0.0;
    // Keeps track of the amount of frames
    unsigned int fpsCount = 0;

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
        timeManager.Tick();
        fpsCount++;
        timeAccumulator += timeManager.GetDeltaTime();
        if (timeAccumulator >= timeDiff)
        {
            // Update window title with FPS and ms
            double fps = static_cast<double>(fpsCount) / timeAccumulator;
            double ms  = (timeAccumulator / fpsCount) * 1000.0;

            std::string newTitle = std::format("{:.0f} FPS / {:.2f} ms", fps, ms);
            window->Rename(newTitle.c_str());

            fpsCount = 0;
            timeAccumulator -= timeDiff;
        }

        int width  = 0;
        int height = 0;
        window->GetSize(&width, &height);
        UniformBufferObject uboCamera{};

        uboCamera.model = Matrix4::CreateZRotationMatrix(timeManager.GetElapsedTime() * (90.0f * PI / 180.0f));
        obj->transform  = Matrix4::CreateZRotationMatrix(timeManager.GetElapsedTime() * (90.0f * PI / 180.0f));
        uboCamera.view  = Matrix4::LookAt(Vector3(1.0f, 1.0f, 1.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f));
        uboCamera.proj  = Matrix4::GetPerspectiveMatrix(width, height, 0.1f, 10.0f, 90.f);
        uboCamera.proj(1, 1) *= -1;

        renderer.UpdateUniformBuffers(&uboCamera, sizeof(uboCamera));

        renderer.DrawFrame();
    }

    renderer.WaitIdle();
    resourceManager->UnloadMesh(meshHandle);
    MI_default.reset();
    M_default.reset();
}

void Application::Cleanup()
{
    resourceManager->UnloadAll();
    renderer.Shutdown();
    window.reset();
}
