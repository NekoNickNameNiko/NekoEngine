#include <Renderer/renderer.h>
#include <Resources/material_instance.h>
#include <Components/mesh_renderer.h>
#include <Logs/log.h>

#include <RHI/Include/i_render_hardware_interface.h>
#include <RHI/Vulkan/vulkan_pch.h>

// Resource
#include <Resources/mesh.h>
#include <Resources/material.h>
#include <RHI/Include/i_texture.h>

DEFINE_LOG_CATEGORY(LogRenderer)

void Renderer::Init(void* _window, RHI::RHI_API api)
{
    LOG(logInfo, LogRenderer, "Start Initialization")
    window = _window;
    switch (api)
    {
        case RHI::RHI_API::Vulkan:
            {
                LOG(logInfo, LogRenderer, "Initializing Vulkan Renderer...")
                device = RHI::CreateDevice(RHI::RHI_API::Vulkan, window);

                uint32_t extensionCount = 0;

                std::vector<VkExtensionProperties> extensions(extensionCount);

                vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data()); // get all extensions

                LOG(logTemp, LogRenderer, extensionCount, " extensions supported")

                for (const auto& extension : extensions)
                {
                    LOG(logTemp, LogRenderer, extension.extensionName)
                }
            }
            break;
        case RHI::RHI_API::None:
            LOG(logFatal, LogRenderer, "No RHI API selected!")
            break;
        default:
            LOG(logFatal, LogRenderer, "Unsupported RHI API selected!")
            break;
    }
    if (device == nullptr)
        return;

    CreateFrameResources();
    LOG(logInfo, LogRenderer, "End Initialization")
}

void Renderer::WaitIdle()
{
    device->WaitIdle();
}

void Renderer::RecreateFrames()
{
    LOG(logInfo, LogRenderer, "Screen Size Edited, Recreating frames resources...")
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

    swapchain->Resize(width, height);
}

void Renderer::Shutdown()
{
    LOG(logInfo, LogRenderer, "Renderer Shutdown...")

    // for (auto* obj : renderedInstances)
    //{
    //     for (auto* descriptorSet : obj->descriptorSets)
    //     {
    //         delete descriptorSet;
    //     }
    //     delete obj;
    // }
    renderedInstances.clear();
    globalCommandpool.release();
    // 1. Sync objects
    for (size_t i = 0; i < frameContext.size(); i++)
    {
        frameContext[i].inFlightFences.release();
        frameContext[i].cmdbuffers.clear(); // Just in case
        frameContext[i].pool.release();
    }

    swapchain.release();
    device.release();

    // delete descriptorPool;
}

void Renderer::RecordCommandBuffer(RHI::ICommandBuffer* commandBuffer)
{
    RHI::ITexture* target = swapchain->GetCurrentTexture();
    commandBuffer->Reset();
    commandBuffer->Begin();
    commandBuffer->TransitionTexture(target, RHI::ResourceState::Undefined, RHI::ResourceState::RenderTarget);
    commandBuffer->BeginRendering({}); // TODO : create rendering desc

    commandBuffer->SetViewport({ 0.0f, 0.0f, (float)swapchain->GetWidth(), (float)swapchain->GetHeight(), 0.0f, 1.0f });
    commandBuffer->SetScissor({ 0, 0, swapchain->GetWidth(), swapchain->GetHeight() });

    for (const auto& obj : renderedInstances)
    {
        obj->Record(commandBuffer, swapchain->GetImageIndex());
    }

    commandBuffer->EndRendering();

    commandBuffer->TransitionTexture(target, RHI::ResourceState::RenderTarget, RHI::ResourceState::Present);
    commandBuffer->End();
}

void Renderer::UpdateUniformBuffers(const void* data, size_t size)
{
    for (auto& ctx : renderedInstances)
    {
        ctx->materialInstance->GetFrameBuffers()[currentFrame]->Update(data, size);
    }
}

// Material* Renderer::CreateMaterial(const char* _vertPath, const char* _fragPath, size_t _uniformBufferSize)
//{
//     LOG(logTemp, LogRenderer, "Create Material...")
//     Material* mat = new Material();
//
//     if (std::filesystem::exists(_vertPath))
//         mat->SetVertexShader(std::move(device->CreateShader(_vertPath, RHI::ShaderType::Vertex)));
//     else
//         throw std::runtime_error("Vertex shader path is invalid !");
//
//     if (std::filesystem::exists(_vertPath))
//         mat->SetFragmentShader(std::move(device->CreateShader(_fragPath, RHI::ShaderType::Fragment)));
//     else
//         throw std::runtime_error("Fragment shader path is invalid !");
//
//     RHI::DescriptorBinding bind{};
//     bind.binding = 0;
//     bind.count   = 1;
//     bind.type    = RHI::DescriptorType::UniformBuffer;
//     bind.stages  = RHI::ShaderStage::Vertex;
//
//     RHI::DescriptorSetLayoutDesc descLayout{};
//     descLayout.bindings.push_back(bind);
//
//     RHI::IDescriptorSetLayout* descSetLayout = descriptorLayoutCache.GetOrCreate(*device, descLayout);
//
//     std::vector<RHI::Format> colorFormats{ RHI::Format::D32_FLOAT };
//
//     RHI::GraphicsPipelineDesc graphicsPipelineDesc{};
//     graphicsPipelineDesc.vertexShader   = mat->GetVertexShader();
//     graphicsPipelineDesc.fragmentShader = mat->GetFragmentShader();
//     graphicsPipelineDesc.layout         = descSetLayout;
//     graphicsPipelineDesc.colorFormats   = colorFormats;
//     graphicsPipelineDesc.depthFormat    = RHI::Format::D32_FLOAT;
//     graphicsPipelineDesc.stencilFormat  = RHI::Format::D32_FLOAT;
//
//     std::unique_ptr<RHI::IPipeline> pipeline = device->CreatePipeline(graphicsPipelineDesc);
//     mat->SetPipeline(std::move(pipeline));
//
//     mat->SetDescriptorSetLayout(descSetLayout);
//     mat->SetUniformBufferSize(_uniformBufferSize);
//     return mat;
// }

// MaterialInstance* Renderer::CreateMaterialInstance(Material& mat)
//{
//     LOG(logTemp, LogRenderer, "Create Material Instance...")
//     std::vector<std::unique_ptr<RHI::IBuffer>> ubos;
//     for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
//     {
//         // TODO : move it out
//         RHI::BufferDesc bufferDesc{};
//         bufferDesc.type                   = RHI::BufferType::UniformBuffer;
//         bufferDesc.data                   = nullptr;
//         bufferDesc.size                   = (uint32_t)mat.GetUniformBufferSize();
//         std::unique_ptr<RHI::IBuffer> ubo = device->CreateBuffer(globalCommandpool.get(), bufferDesc);
//
//         ubos.push_back(std::move(ubo));
//     }
//
//     return new MaterialInstance(mat, std::move(ubos));
// }

// Mesh* Renderer::CreateMesh(const std::vector<Vertex>& vertex, const std::vector<uint16_t>& index)
//{
//     LOG(logTemp, LogRenderer, "Create Mesh...")
//     Mesh* mesh = new Mesh();
//
//     mesh->SetVertex(vertex);
//     mesh->SetIndex(index);
//
//     RHI::IBuffer* vertexBuffer = device->CreateBuffer();
//     RHI::IBuffer* indexBuffer  = device->CreateBuffer();
//
//     vertexBuffer->CreateBuffer(device, commandPool, RHI::BufferType::VertexBuffer, vertex.data(), vertex.size() * sizeof(Vertex));
//     indexBuffer->CreateBuffer(device, commandPool, RHI::BufferType::IndexBuffer, index.data(), index.size() * sizeof(uint16_t));
//
//     mesh->SetVertexBuffer(vertexBuffer);
//     mesh->SetIndexBuffer(indexBuffer);
//
//     return mesh;
// }

// void Renderer::DestroyMesh(Mesh* mesh)
//{
//     mesh->GetVertexBuffer()->DestroyBuffer(device);
//     delete mesh->GetVertexBuffer();
//     mesh->GetIndexBuffer()->DestroyBuffer(device);
//     delete mesh->GetIndexBuffer();
//     delete mesh;
// }
//
// void Renderer::DestroyMaterial(Material* mat)
//{
//     mat->GetPipeline()->DestroyPipeline(device);
//     mat->GetDescriptorSetLayout()->DestroyDescriptorSetLayout(device);
//     mat->GetVertexShader()->DestroyShader(device);
//     mat->GetFragmentShader()->DestroyShader(device);
//     delete mat->GetPipeline();
//     delete mat->GetDescriptorSetLayout();
//     delete mat->GetVertexShader();
//     delete mat->GetFragmentShader();
//     delete mat;
// }

// void Renderer::DestroyMaterialInstance(MaterialInstance* instance)
//{
//     delete instance;
// }
//
void Renderer::CreateFrameResources()
{
    LOG(logInfo, LogRenderer, "Creating Frame Resource...")
    swapchain         = device->CreateSwapchain(window);
    globalCommandpool = device->CreateCommandPool();
    for (auto& f : frameContext)
    {
        f.pool = device->CreateCommandPool();
        f.cmdbuffers.push_back(globalCommandpool->AllocateCommandBuffer()); // TODO : Use frameContext Pool
        // f.cmdbuffers.push_back(f.pool->AllocateCommandBuffer());
        f.inFlightFences = device->CreateFence(); // Default true
    }
}

// RHI::Objet* Renderer::CreateContext(const RHI::ContextCreateInfo& info)
//{
//     LOG(logTemp, LogRenderer, "Create Context...")
//     if (info.mesh == nullptr || info.materialInstance == nullptr)
//     {
//         LOG(logError, LogRenderer, "Context Creating failed, ContextInfo Mesh or Material not Set")
//         return nullptr;
//     }
//
//     RHI::Objet* context = new RHI::Objet();
//
//     context->materialInstance = info.materialInstance;
//     context->meshRenderer     = info.mesh;
//
//     renderedInstances.push_back(context);
//     return context;
// }
//
void Renderer::Finalize()
{
    LOG(logInfo, LogRenderer, "Finalize all Context DescriptorSet...")
    descriptorPool = device->CreateDescriptorPool(swapchain->GetFrameCount() * renderedInstances.size());

    for (auto& context : renderedInstances)
    {
        for (uint32_t i = 0; i < swapchain->GetFrameCount(); i++)
        {

            context->descriptorSets.push_back(std::move(
                device->CreateDescriptorSet(context->materialInstance->GetParentMaterial().GetDescriptorSetLayout(), descriptorPool.get(), context->materialInstance->GetFrameBuffers()[i].get())));
        }
    }
}

void Renderer::DrawFrame()
{
    frameContext[currentFrame].inFlightFences->WaitForFence();

    RHI::Result result = swapchain->AcquireNextImage(currentFrame);
    if (result == RHI::Result::NeedResize)
    {
        framebufferResized = false;
        RecreateFrames();
        return;
    }
    else if (result != RHI::Result::Success)
    {
        LOG(logFatal, LogRenderer, "failed to acquire swap chain image!")
    }

    frameContext[currentFrame].inFlightFences->ResetFence();

    RecordCommandBuffer(frameContext[currentFrame].cmdbuffers[0].get());

    device->Submit(frameContext[currentFrame].cmdbuffers[0].get(), swapchain.get(), frameContext[currentFrame].inFlightFences.get());
    result = swapchain->Present();

    if (result == RHI::Result::NeedResize)
    {
        framebufferResized = false;
        RecreateFrames();
    }
    else if (result != RHI::Result::Success)
    {
        LOG(logFatal, LogRenderer, "failed to present swap chain image!")
    }

    currentFrame = (currentFrame + 1) % FRAMES_IN_FLIGHT;
}

void RHI::Objet::Record(RHI::ICommandBuffer* cmd, uint32_t frameIndex) const
{
    IPipeline* pipeline = materialInstance->GetParentMaterial().GetPipeline();
    Mesh*      mesh     = meshRenderer->GetMesh();
    cmd->BindPipeline(pipeline);
    cmd->BindVertexBuffer(mesh->GetVertexBuffer());
    cmd->BindIndexBuffer(mesh->GetIndexBuffer(), mesh->GetIndexType());
    cmd->BindDescriptorSet(descriptorSets[frameIndex].get(), pipeline);
    cmd->DrawIndexed(mesh->GetIndexCount());
}

RHI::IDescriptorSetLayout* RHI::DescriptorLayoutCache::GetOrCreate(IDevice& _device, const DescriptorSetLayoutDesc& _descLayout)
{
    auto it = layouts.find(_descLayout);
    if (it != layouts.end())
        return it->second.get();

    auto  layout = _device.CreateDescriptorSetLayout(_descLayout);
    auto* raw    = layout.get();
    layouts.emplace(_descLayout, std::move(layout));
    return raw;
}
