#pragma once

#include <vector>
#include <array>
#include <unordered_map>

#include <RHI/Include/i_type.h>
#include <RHI/Include/i_render_hardware_interface.h>
#include <RHI/Include/rhi_pch.h>
#include <Window/window.h>
#include <Logs/log_macro.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRenderer)

class Mesh;
class MeshRenderer;
class Material;
class MaterialInstance;

namespace RHI
{
    class IDevice;
    class ISwapchain;
    class IDescriptorSetLayout;
} // namespace RHI

struct Objet
{
        Math::Matrix4     transform;
        MaterialInstance* materialInstance;
        MeshRenderer*     meshRenderer;

        std::vector<std::unique_ptr<RHI::IDescriptorSet>> descriptorSets;

        void Record(RHI::ICommandBuffer* cmd, uint32_t frameIndex) const;
};

struct ContextCreateInfo
{
        MaterialInstance* materialInstance;
        MeshRenderer*     meshRenderer;
};

struct FrameContext
{
        std::unique_ptr<RHI::ICommandPool>                pool;
        std::vector<std::unique_ptr<RHI::ICommandBuffer>> cmdbuffers;
        std::unique_ptr<RHI::IFence>                      inFlightFences;
};

struct MaterialDesc
{
        const char* vertPath = nullptr;
        const char* fragPath = nullptr;

        std::vector<RHI::DescriptorBinding> bindings;
        std::vector<RHI::Format>            colorFormats  = { RHI::Format::NK_BGRA8_SRGB };
        RHI::Format                         depthFormat   = RHI::Format::NK_D32_FLOAT_S8_UINT;
        RHI::Format                         stencilFormat = RHI::Format::NK_UNDEFINED;
        RHI::RasterizerDesc                 rasterizerDesc;

        size_t uniformBufferSize = 0;
};

class DescriptorLayoutCache
{
        std::unordered_map<RHI::DescriptorSetLayoutDesc, std::unique_ptr<RHI::IDescriptorSetLayout>, RHI::DescriptorSetLayoutDescHash> layouts;

    public:

        class RHI::IDescriptorSetLayout* GetOrCreate(RHI::IDevice&, const RHI::DescriptorSetLayoutDesc&);
        void                             Clear();
};

namespace Window
{
    class IWindow;
}

class Renderer
{
        std::unique_ptr<RHI::IDevice>              device;
        std::unique_ptr<RHI::ISwapchain>           swapchain;
        std::vector<Objet*>                        renderedInstances;
        std::array<FrameContext, FRAMES_IN_FLIGHT> frameContext;
        std::unique_ptr<RHI::IDescriptorPool>      descriptorPool;
        DescriptorLayoutCache                      descriptorLayoutCache;
        std::unique_ptr<RHI::IRenderTarget>        postProcessTarget;
        std::unique_ptr<RHI::ICommandPool>         globalCommandpool = nullptr; // Replace it by the framecontext pool

        uint32_t currentFrame       = 0;
        bool     framebufferResized = false;

        Window::IWindow* window;
        bool             minimized = false;

    public:

        void Init(Window::IWindow* _window, RHI::RHI_API _api);

        void Finalize();
        void DrawFrame();

        void WaitIdle();

        // Resize
        void OnResize()
        {
            framebufferResized = true;
        }

        void RecreateFrames();

        void Shutdown();
        void UpdateUniformBuffers(const void* _data, size_t _size);

        // Resources

        Objet*            CreateContext(const ContextCreateInfo& _info);
        Mesh*             CreateMesh(const std::vector<RHI::Vertex>& _vertices, const std::vector<uint16_t>& _indices);
        Material*         CreateMaterial(const MaterialDesc& _desc);
        MaterialInstance* CreateMaterialInstance(Material& mat);

        void DestroyMesh(Mesh* mesh);
        void DestroyMaterial(Material* mat);
        void DestroyMaterialInstance(MaterialInstance* instance);

    private:

        void RecordCommandBuffer(RHI::ICommandBuffer* cmd);
        void CreateFrameResources(); // framebuffers, commandbuffers, semaphores, fences
};
