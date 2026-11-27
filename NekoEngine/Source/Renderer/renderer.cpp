#include <Renderer/renderer.h>
#include <RHI/Vulkan/i_render_hardware_interface_vulkan.h>
#include <Resources/material_instance.h>
#include <Components/mesh_renderer.h>
#include <Logs/log.h>

// Resource
#include <Resources/mesh.h>
#include <Resources/material.h>

DEFINE_LOG_CATEGORY(LogRenderer)

void Renderer::Init(void* _window, RHI::RHI_API api)
{
    window = _window;
    switch (api)
    {
        case RHI::RHI_API::Vulkan:
            {
                rhi = new RHI::IRenderHardwareInterfaceVulkan(); // currently vulkan only
                LOG(logInfo, LogRenderer, "Initializing Vulkan Renderer...");
                uint32_t extensionCount = 0;
                std::vector<VkExtensionProperties> extensions(extensionCount);
                vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data()); // get all extensions

                LOG(logTemp, LogRenderer, extensionCount, " extensions supported");

                for (const auto& extension : extensions)
                {
                    LOG(logTemp, LogRenderer, extension.extensionName);
                }
            }
            break;
        case RHI::RHI_API::None:
            LOG(logFatal, LogRenderer, "No RHI API selected!");
            break;
        default:
            LOG(logFatal, LogRenderer, "Unsupported RHI API selected!");
            break;
    }
    if (rhi == nullptr)
        return;

    CreateFrameResources();

    LOG(logInfo, LogRenderer, "Creating Frame Resource...");
    instance->CreateInstance(_window);
    surface->CreateSurface(instance, _window);
    device->CreateDevice(instance, surface);
    swapchain->CreateSwapchain(_window, device, surface);
    renderpass->CreateRenderPass(device, swapchain);

    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        framebuffers.push_back(rhi->CreateFramebuffer());
        framebuffers[i]->CreateFrameBuffer(device, swapchain, renderpass, i);
    }

    commandPool->CreateCommandPool(device);
    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        commandBuffers.push_back(rhi->CreateCommandBuffer());
        commandBuffers[i]->CreateCommandBuffer(device, commandPool);
    }

    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        submit_semaphores.push_back(rhi->CreateSemaphoreA());
        acquire_semaphores.push_back(rhi->CreateSemaphoreA());
        inFlightFences.push_back(rhi->CreateFence());

        submit_semaphores[i]->CreateSemaphoreA(device);
        acquire_semaphores[i]->CreateSemaphoreA(device);

        inFlightFences[i]->CreateFence(device);
    }
}

void Renderer::WaitIdle() { device->WaitIdle(); }

void Renderer::CleanupFrames()
{
    swapchain->DestroySwapchain(device);
    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        framebuffers[i]->DestroyFrameBuffer(device);
    }
}

void Renderer::RecreateFrames()
{
    LOG(logInfo, LogRenderer, "Screen Size Edited, Recreating frames resources...");
    int width = 0, height = 0;
    SDL_Vulkan_GetDrawableSize((SDL_Window*)window, &width, &height);
    while (width == 0 || height == 0)
    {
        SDL_Vulkan_GetDrawableSize((SDL_Window*)window, &width, &height);

        SDL_Event event;
        SDL_WaitEvent(&event);

        if (event.type == SDL_QUIT)
            return;
    }

    device->WaitIdle();

    CleanupFrames();

    swapchain->CreateSwapchain(window, device, surface);
    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        framebuffers[i]->CreateFrameBuffer(device, swapchain, renderpass, i);
    }
}

void Renderer::Shutdown()
{
    LOG(logInfo, LogRenderer, "Renderer Shutdown...");
    CleanupFrames();

    descriptorPool->DestroyDescriptorPool(device);

    for (auto* obj : renderedInstances)
    {
        for (auto* descriptorSet : obj->descriptorSets)
        {
            delete descriptorSet;
        }
        delete obj;
    }
    renderedInstances.clear();

    // 1. Sync objects
    for (size_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        acquire_semaphores[i]->DestroySemaphore(device);
        submit_semaphores[i]->DestroySemaphore(device);
        inFlightFences[i]->DestroyFence(device);

        delete acquire_semaphores[i];
        delete submit_semaphores[i];
        delete inFlightFences[i];
    }
    acquire_semaphores.clear();
    submit_semaphores.clear();
    inFlightFences.clear();

    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        commandBuffers[i]->DestroyCommandBuffer(device);
        delete commandBuffers[i];
    }
    commandBuffers.clear();

    commandPool->DestroyCommandPool(device);

    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        delete framebuffers[i];
    }
    framebuffers.clear();

    renderpass->DestroyRenderPass(device);
    device->DestroyDevice();
    surface->DestroySurface(instance);
    instance->DestroyInstance();

    delete rhi;
    delete instance;
    delete surface;
    delete device;
    delete swapchain;
    delete renderpass;
    delete commandPool;
    delete descriptorPool;
}

void Renderer::RecordCommandBuffer(RHI::ICommandBuffer* commandBuffer, uint32_t imageIndex)
{
    commandBuffer->Reset();
    commandBuffer->Begin();

    renderpass->BeginRenderPass(commandBuffer, framebuffers[imageIndex], swapchain);

    commandBuffer->SetViewport(0.0f, 0.0f, (float)swapchain->GetWidth(), (float)swapchain->GetHeight(), 0.0f, 1.0f);
    commandBuffer->SetScissor(0, 0, (float)swapchain->GetWidth(), (float)swapchain->GetHeight());

    for (const auto& obj : renderedInstances)
    {
        obj->Bind(commandBuffer, currentFrame);
        obj->Draw(commandBuffer);
    }

    renderpass->EndRenderPass(commandBuffer);

    commandBuffer->End();
}

void Renderer::UpdateUniformBuffers(const void* data, size_t size)
{
    for (auto& ctx : renderedInstances)
    {
        ctx->materialInstance->GetFrameBuffers()[currentFrame]->Update(data, size);
    }
}

RHI::IPipeline* Renderer::CompilePipeline(RHI::IShader* vert, RHI::IShader* frag, RHI::IPipeline* pipeline, RHI::IDescriptorSetLayout* descriptorSetLayout)
{
    LOG(logTemp, LogRenderer, "Compile Pipeline...");
    pipeline->SetShader(vert, frag);
    pipeline->CreatePipeline(device, renderpass, swapchain, descriptorSetLayout);
    return pipeline;
}

Material* Renderer::CreateMaterial(const char* _vertPath, const char* _fragPath, size_t _uniformBufferSize)
{
    LOG(logTemp, LogRenderer, "Create Material...");
    Material* mat = new Material();

    RHI::IPipeline* pipeline = rhi->CreatePipeline();
    RHI::IDescriptorSetLayout* descSetLayout = rhi->CreateDescriptorSetLayout();

    RHI::IShader* vert = rhi->CreateShader();
    RHI::IShader* frag = rhi->CreateShader();

    if (std::filesystem::exists(_vertPath))
        vert->CreateShader(device, _vertPath, RHI::ShaderType::Vertex);
    else
        throw std::runtime_error("Vertex shader path is invalid !");

    if (std::filesystem::exists(_vertPath))
        frag->CreateShader(device, _fragPath, RHI::ShaderType::Fragment);
    else
        throw std::runtime_error("Fragment shader path is invalid !");

    descSetLayout->CreateDescriptorSetLayout(device);
    mat->SetPipeline(CompilePipeline(vert, frag, pipeline, descSetLayout));

    mat->SetDescriptorSetLayout(descSetLayout);
    mat->SetVertexShader(vert);
    mat->SetFragmentShader(frag);
    mat->SetUniformBufferSize(_uniformBufferSize);
    return mat;
}

MaterialInstance* Renderer::CreateMaterialInstance(Material& mat)
{
    LOG(logTemp, LogRenderer, "Create Material Instance...");
    std::vector<RHI::IBuffer*> ubos;
    for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
    {
        RHI::IBuffer* ubo = rhi->CreateBuffer();
        ubo->CreateBuffer(device, commandPool, RHI::BufferType::UniformBuffer, nullptr, (uint32_t)mat.GetUniformBufferSize());
        ubos.push_back(ubo);
    }

    return new MaterialInstance(mat, std::move(ubos));
}

Mesh* Renderer::CreateMesh(const std::vector<Vertex>& vertex, const std::vector<uint16_t>& index)
{
    LOG(logTemp, LogRenderer, "Create Mesh...");
    Mesh* mesh = new Mesh();

    mesh->SetVertex(vertex);
    mesh->SetIndex(index);

    RHI::IBuffer* vertexBuffer = rhi->CreateBuffer();
    RHI::IBuffer* indexBuffer = rhi->CreateBuffer();

    vertexBuffer->CreateBuffer(device, commandPool, RHI::BufferType::VertexBuffer, vertex.data(), vertex.size() * sizeof(Vertex));
    indexBuffer->CreateBuffer(device, commandPool, RHI::BufferType::IndexBuffer, index.data(), index.size() * sizeof(uint16_t));

    mesh->SetVertexBuffer(vertexBuffer);
    mesh->SetIndexBuffer(indexBuffer);

    return mesh;
}

void Renderer::DestroyMesh(Mesh* mesh)
{
    mesh->GetVertexBuffer()->DestroyBuffer(device);
    delete mesh->GetVertexBuffer();
    mesh->GetIndexBuffer()->DestroyBuffer(device);
    delete mesh->GetIndexBuffer();
    delete mesh;
}

void Renderer::DestroyMaterial(Material* mat)
{
    mat->GetPipeline()->DestroyPipeline(device);
    mat->GetDescriptorSetLayout()->DestroyDescriptorSetLayout(device);
    mat->GetVertexShader()->DestroyShader(device);
    mat->GetFragmentShader()->DestroyShader(device);
    delete mat->GetPipeline();
    delete mat->GetDescriptorSetLayout();
    delete mat->GetVertexShader();
    delete mat->GetFragmentShader();
    delete mat;
}

void Renderer::DestroyMaterialInstance(MaterialInstance* instance)
{
    for (auto& ubo : instance->GetFrameBuffers())
    {
        ubo->DestroyBuffer(device);
        delete ubo;
    }
    delete instance;
}

void Renderer::CreateFrameResources()
{
    instance = rhi->CreateInstance();
    surface = rhi->CreateSurface();
    device = rhi->CreateDevice();
    swapchain = rhi->CreateSwapchain();
    renderpass = rhi->CreateRenderPass();
    commandPool = rhi->CreateCommandPool();
    descriptorPool = rhi->CreateDescriptorPool();
}

RHI::Objet* Renderer::CreateContext(const RHI::ContextCreateInfo& info)
{
    LOG(logTemp, LogRenderer, "Create Context...");
    if (info.mesh == nullptr || info.materialInstance == nullptr)
    {
        LOG(logError, LogRenderer, "Context Creating failed, ContextInfo Mesh or Material not Set");
        return nullptr;
    }

    RHI::Objet* context = new RHI::Objet();

    context->materialInstance = info.materialInstance;
    context->mesh = info.mesh;

    renderedInstances.push_back(context);
    return context;
}

void Renderer::Finalize()
{
    LOG(logInfo, LogRenderer, "Finalize all Context DescriptorSet...");
    descriptorPool->CreateDescriptorPool(device, swapchain->GetFrameCount() * renderedInstances.size());

    for (auto& context : renderedInstances)
    {
        for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
        {
            RHI::IDescriptorSet* ds = rhi->CreateDescriptorSet();
            ds->CreateDescriptorSets(device, context->materialInstance->GetParentMaterial().GetDescriptorSetLayout(), descriptorPool, context->materialInstance->GetFrameBuffers()[i]);
            context->descriptorSets.push_back(ds);
        }
    }
}

void Renderer::DrawFrame()
{
    inFlightFences[currentFrame]->WaitForFence(device);

    uint32_t imageIndex;
    RHI::Result result = swapchain->AcquireNextImage(device, submit_semaphores[currentFrame], imageIndex);
    if (result == RHI::Result::NeedResize)
    {
        framebufferResized = false;
        RecreateFrames();
        return;
    }
    else if (result != RHI::Result::Success)
    {
        LOG(logFatal, LogRenderer, "failed to acquire swap chain image!");
    }

    inFlightFences[currentFrame]->ResetFence(device);

    RHI::ICommandBuffer* commandBuffer = commandBuffers[currentFrame];
    RecordCommandBuffer(commandBuffer, imageIndex);

    device->Submit(commandBuffer, submit_semaphores[currentFrame], acquire_semaphores[imageIndex], inFlightFences[currentFrame]);
    result = device->Present(swapchain, acquire_semaphores[imageIndex], imageIndex);

    if (result == RHI::Result::NeedResize)
    {
        framebufferResized = false;
        RecreateFrames();
    }
    else if (result != RHI::Result::Success)
    {
        LOG(logFatal, LogRenderer, "failed to present swap chain image!");
    }

    currentFrame = (currentFrame + 1) % swapchain->GetFrameCount();
}

void RHI::Objet::Bind(RHI::ICommandBuffer* cmd, uint32_t frameIndex) const
{
    materialInstance->GetParentMaterial().GetPipeline()->Bind(cmd);
    mesh->GetMesh()->GetVertexBuffer()->Bind(cmd);
    mesh->GetMesh()->GetIndexBuffer()->Bind(cmd);
    descriptorSets[frameIndex]->Bind(cmd, materialInstance->GetParentMaterial().GetPipeline());
}

void RHI::Objet::Draw(RHI::ICommandBuffer* cmd) const { cmd->DrawIndex(mesh->GetMesh()->GetIndexCount()); }