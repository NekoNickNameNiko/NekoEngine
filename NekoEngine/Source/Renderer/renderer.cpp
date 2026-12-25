#include <Renderer/renderer.h>
#include <Resources/material_instance.h>
#include <Components/mesh_renderer.h>
#include <Logs/log.h>

#include <RHI/Include/i_device.h>

// Resource
#include <Resources/mesh.h>
#include <Resources/material.h>
#include <RHI/Include/i_texture.h>

DEFINE_LOG_CATEGORY(LogRenderer)

void Renderer::Init(Window::IWindow* _window, RHI::RHI_API api)
{
    LOG(logInfo, LogRenderer, "Start Initialization");
    window = _window;
    switch (api)
    {
        case RHI::RHI_API::NK_VULKAN:
            {
                LOG(logInfo, LogRenderer, "Initializing Vulkan Renderer...");
                device = RHI::CreateDevice(RHI::RHI_API::NK_VULKAN, window);
            }
            break;
        case RHI::RHI_API::NK_NONE:
            LOG(logFatal, LogRenderer, "No RHI API selected!");
            break;
        default:
            LOG(logFatal, LogRenderer, "Unsupported RHI API selected!");
            break;
    }
    if (device == nullptr)
        return;

    CreateFrameResources();
    LOG(logInfo, LogRenderer, "End Initialization");
}

void Renderer::WaitIdle()
{
    device->WaitIdle();
}

void Renderer::RecreateFrames()
{
    if (swapchain->Resize() == RHI::Result::NK_MINIMIZED)
    {
        minimized = true;
        return;
    }
    minimized = false;
}

void Renderer::Shutdown()
{
    LOG(logInfo, LogRenderer, "Renderer Shutdown...");

    descriptorLayoutCache.Clear();
    descriptorPool.reset();
    globalCommandpool.reset();
    for (Objet* obj : renderedInstances)
    {
        for (std::unique_ptr<RHI::IDescriptorSet>& descSet : obj->descriptorSets)
        {
            descSet.reset();
        }
        delete obj;
    }
    renderedInstances.clear();

    for (size_t i = 0; i < frameContext.size(); i++)
    {
        frameContext[i].inFlightFences.reset();
        frameContext[i].cmdbuffers.clear(); // Just in case
        frameContext[i].pool.reset();
    }

    swapchain.reset();
    device.reset();
}

void Renderer::RecordCommandBuffer(RHI::ICommandBuffer* commandBuffer)
{
    RHI::ITexture*     target     = swapchain->GetCurrentTexture();
    RHI::ITextureView* targetView = swapchain->GetCurrentTextureView();

    RHI::RenderingAttachment attach{};
    attach.target = targetView;

    RHI::RenderingDesc renderDesc{};
    renderDesc.width  = swapchain->GetWidth();
    renderDesc.height = swapchain->GetHeight();
    renderDesc.colors.push_back(attach);

    commandBuffer->Reset();
    commandBuffer->Begin();
    commandBuffer->TransitionTexture(target, RHI::ResourceState::NK_UNDEFINED, RHI::ResourceState::NK_COLOR_ATTACHMENT);

    commandBuffer->BeginRendering(renderDesc); // TODO : create rendering desc

    commandBuffer->SetViewport({ 0.0f, 0.0f, (float)swapchain->GetWidth(), (float)swapchain->GetHeight(), 0.0f, 1.0f });
    commandBuffer->SetScissor({ 0, 0, swapchain->GetWidth(), swapchain->GetHeight() });

    for (const auto& obj : renderedInstances)
    {
        obj->Record(commandBuffer, currentFrame);
    }

    commandBuffer->EndRendering();

    commandBuffer->TransitionTexture(target, RHI::ResourceState::NK_COLOR_ATTACHMENT, RHI::ResourceState::NK_PRESENT);
    commandBuffer->End();
}

void Renderer::UpdateUniformBuffers(const void* data, size_t size)
{
    for (auto& ctx : renderedInstances)
    {
        ctx->materialInstance->GetFrameBuffers()[currentFrame]->Update(data, size);
    }
}

Material* Renderer::CreateMaterial(const MaterialDesc& _desc)
{
    LOG(logTemp, LogRenderer, "Create Material...");

    if (!_desc.vertPath || !_desc.fragPath)
    {
        LOG(logError, LogRenderer, "Missing shader path");
        return nullptr;
    }
    if (!std::filesystem::exists(_desc.vertPath))
    {
        LOG(logError, LogRenderer, "Vertex shader not found: ", _desc.vertPath);
        return nullptr;
    }
    if (!std::filesystem::exists(_desc.fragPath))
    {
        LOG(logError, LogRenderer, "Fragment shader not found: ", _desc.fragPath);
        return nullptr;
    }

    std::unique_ptr<Material> mat = std::make_unique<Material>();

    RHI::ShaderDesc vertDesc{};
    vertDesc.shaderPath = _desc.vertPath;
    vertDesc.stage      = RHI::ShaderStage::NK_VERTEX;
    vertDesc.type       = RHI::ShaderType::NK_VERTEX;

    RHI::ShaderDesc fragDesc{};
    fragDesc.shaderPath = _desc.fragPath;
    fragDesc.stage      = RHI::ShaderStage::NK_FRAGMENT;
    fragDesc.type       = RHI::ShaderType::NK_FRAGMENT;

    mat->SetVertexShader(device->CreateShader(vertDesc));
    mat->SetFragmentShader(device->CreateShader(fragDesc));

    if (!mat->GetVertexShader() || !mat->GetFragmentShader())
    {
        LOG(logError, LogRenderer, "Shader creation failed");
        return nullptr;
    }

    RHI::DescriptorSetLayoutDesc layoutDesc{};
    layoutDesc.bindings               = _desc.bindings;
    RHI::IDescriptorSetLayout* layout = descriptorLayoutCache.GetOrCreate(*device, layoutDesc);

    RHI::GraphicsPipelineDesc pipeDesc{};
    pipeDesc.vertexShader   = mat->GetVertexShader();
    pipeDesc.fragmentShader = mat->GetFragmentShader();
    pipeDesc.layout         = layout;
    pipeDesc.colorFormats   = _desc.colorFormats;
    pipeDesc.depthFormat    = _desc.depthFormat;
    pipeDesc.stencilFormat  = _desc.stencilFormat;
    pipeDesc.vertexLayout   = RHI::DefaultVertexLayout(); // TODO : Edit it to the player
    pipeDesc.rasterizerDesc = _desc.rasterizerDesc;

    std::unique_ptr<RHI::IPipeline> pipeline = device->CreatePipeline(pipeDesc);
    if (!pipeline)
    {
        LOG(logError, LogRenderer, "Pipeline creation failed");
        return nullptr;
    }

    mat->SetPipeline(std::move(pipeline));
    mat->SetDescriptorSetLayout(layout);
    mat->SetUniformBufferSize(_desc.uniformBufferSize);

    return mat.release();
}

MaterialInstance* Renderer::CreateMaterialInstance(Material& mat)
{
    LOG(logTemp, LogRenderer, "Create Material Instance...");
    std::vector<std::unique_ptr<RHI::IBuffer>> ubos;
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++)
    {
        RHI::BufferDesc desc{};
        desc.usage                        = RHI::BufferUsage::NK_UNIFORM;
        desc.memory                       = RHI::MemoryProperty::NK_HOST_VISIBLE | RHI::MemoryProperty::NK_HOST_COHERENT;
        desc.size                         = (uint32_t)mat.GetUniformBufferSize();
        desc.persistentMap                = true;
        std::unique_ptr<RHI::IBuffer> ubo = device->CreateBuffer(nullptr, desc);

        ubos.push_back(std::move(ubo));
    }
    std::unique_ptr<MaterialInstance> materialInstance = std::make_unique<MaterialInstance>(mat, std::move(ubos));
    return materialInstance.release();
}

Mesh* Renderer::CreateMesh(const std::vector<RHI::Vertex>& vertex, const std::vector<uint16_t>& index)
{
    LOG(logTemp, LogRenderer, "Create Mesh...");
    Mesh* mesh = new Mesh();

    mesh->SetVertex(vertex);
    mesh->SetIndex(index);

    RHI::BufferDesc bvBuffer{};
    bvBuffer.size        = vertex.size() * sizeof(RHI::Vertex);
    bvBuffer.initialData = vertex.data();
    bvBuffer.usage       = RHI::BufferUsage::NK_VERTEX;

    RHI::BufferDesc biBuffer{};
    biBuffer.size        = index.size() * sizeof(uint16_t);
    biBuffer.initialData = index.data();
    biBuffer.usage       = RHI::BufferUsage::NK_INDEX;

    std::unique_ptr<RHI::IBuffer> vertexBuffer = device->CreateBuffer(globalCommandpool.get(), bvBuffer);
    std::unique_ptr<RHI::IBuffer> indexBuffer  = device->CreateBuffer(globalCommandpool.get(), biBuffer);
    ;

    mesh->SetVertexBuffer(std::move(vertexBuffer));
    mesh->SetIndexBuffer(std::move(indexBuffer));

    return mesh;
}

void Renderer::DestroyMesh(Mesh* _mesh)
{
    delete _mesh;
}

void Renderer::DestroyMaterial(Material* _mat)
{
    delete _mat;
}

void Renderer::DestroyMaterialInstance(MaterialInstance* _instance)
{
    delete _instance;
}

void Renderer::CreateFrameResources()
{
    LOG(logInfo, LogRenderer, "Creating Frame Resource...");
    swapchain = device->CreateSwapchain();

    RHI::RenderTargetDesc postDesc{};
    postDesc.width       = swapchain->GetWidth();
    postDesc.height      = swapchain->GetHeight();
    postDesc.colorFormat = swapchain->GetFormat();
    postDesc.depthFormat = RHI::Format::NK_UNDEFINED;

    postProcessTarget = device->CreateRenderTarget(postDesc);

    globalCommandpool = device->CreateCommandPool();
    for (auto& f : frameContext)
    {
        f.pool = device->CreateCommandPool();
        f.cmdbuffers.push_back(globalCommandpool->AllocateCommandBuffer()); // TODO : Use frameContext Pool
        // f.cmdbuffers.push_back(f.pool->AllocateCommandBuffer());
        f.inFlightFences = device->CreateFence(); // Default true
    }
}

Objet* Renderer::CreateContext(const ContextCreateInfo& info)
{
    LOG(logTemp, LogRenderer, "Create Context...");
    if (info.meshRenderer == nullptr || info.materialInstance == nullptr)
    {
        LOG(logError, LogRenderer, "Context Creating failed, ContextInfo Mesh or Material not Set");
        return nullptr;
    }

    Objet* context = new Objet();

    context->materialInstance = info.materialInstance;
    context->meshRenderer     = info.meshRenderer;

    renderedInstances.push_back(context);
    return context;
}

void Renderer::Finalize()
{
    LOG(logInfo, LogRenderer, "Finalize all Context DescriptorSet...");
    descriptorPool = device->CreateDescriptorPool((uint32_t)(FRAMES_IN_FLIGHT * renderedInstances.size()));

    for (auto& context : renderedInstances)
    {
        for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++)
        {
            RHI::DescriptorWrite write{};
            write.buffer = context->materialInstance->GetFrameBuffers()[i].get();

            RHI::DescriptorWriteList desc{};
            desc.writes.push_back(write);
            context->descriptorSets.push_back(std::move(device->CreateDescriptorSet(context->materialInstance->GetParentMaterial().GetDescriptorSetLayout(), descriptorPool.get(), desc)));
        }
    }
}

void Renderer::DrawFrame()
{
    if (minimized)
        return;
    frameContext[currentFrame].inFlightFences->WaitForFence();

    RHI::Result result = swapchain->AcquireNextImage(currentFrame);
    if (result == RHI::Result::NK_NEED_RESIZE)
    {
        framebufferResized = false;
        RecreateFrames();
        return;
    }
    else if (result != RHI::Result::NK_SUCCESS)
    {
        LOG(logError, LogRenderer, "failed to acquire swap chain image!");
        return;
    }

    frameContext[currentFrame].inFlightFences->ResetFence();

    RecordCommandBuffer(frameContext[currentFrame].cmdbuffers[0].get());

    device->Submit(frameContext[currentFrame].cmdbuffers[0].get(), swapchain.get(), frameContext[currentFrame].inFlightFences.get());
    result = swapchain->Present();

    if (result == RHI::Result::NK_NEED_RESIZE)
    {
        framebufferResized = false;
        RecreateFrames();
    }
    else if (result != RHI::Result::NK_SUCCESS)
    {
        LOG(logError, LogRenderer, "failed to present swap chain image!");
    }

    currentFrame = (currentFrame + 1) % FRAMES_IN_FLIGHT;
}

void Objet::Record(RHI::ICommandBuffer* cmd, uint32_t frameIndex) const
{
    RHI::IPipeline* pipeline = materialInstance->GetParentMaterial().GetPipeline();
    Mesh*           mesh     = meshRenderer->GetMesh();

    // TODO : use game object transform
    PushConstant pc{};
    pc.model = transform;

    cmd->BindPipeline(pipeline);
    cmd->BindVertexBuffer(mesh->GetVertexBuffer());
    cmd->BindIndexBuffer(mesh->GetIndexBuffer(), mesh->GetIndexType());
    cmd->BindDescriptorSet(descriptorSets[frameIndex].get(), pipeline);
    cmd->SetPushConstants(&pc, sizeof(pc));
    cmd->DrawIndexed(mesh->GetIndexCount());
}

RHI::IDescriptorSetLayout* DescriptorLayoutCache::GetOrCreate(RHI::IDevice& _device, const RHI::DescriptorSetLayoutDesc& _descLayout)
{
    auto it = layouts.find(_descLayout);
    if (it != layouts.end())
        return it->second.get();

    std::unique_ptr<RHI::IDescriptorSetLayout> layout = _device.CreateDescriptorSetLayout(_descLayout);
    RHI::IDescriptorSetLayout*                 raw    = layout.get();
    layouts.emplace(_descLayout, std::move(layout));
    return raw;
}

void DescriptorLayoutCache::Clear()
{
    layouts.clear();
}
