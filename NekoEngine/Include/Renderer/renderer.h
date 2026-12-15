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
            MeshRenderer*     mesh;
    };

    struct FrameContext
    {
            std::unique_ptr<RHI::ICommandPool>                pool;
            std::vector<std::unique_ptr<RHI::ICommandBuffer>> cmdbuffers;
            std::unique_ptr<RHI::IFence>                      inFlightFences;
    };

    class DescriptorLayoutCache
    {
            std::unordered_map<DescriptorSetLayoutDesc, std::unique_ptr<IDescriptorSetLayout>, DescriptorSetLayoutDescHash> layouts;

        public:

            class IDescriptorSetLayout* GetOrCreate(IDevice&, const DescriptorSetLayoutDesc&);
            void                        Clear();
    };
} // namespace RHI

namespace Window
{
    class IWindow;
}

class Renderer
{
        std::unique_ptr<RHI::IDevice>                   device;
        std::unique_ptr<RHI::ISwapchain>                swapchain;
        std::vector<RHI::Objet*>                        renderedInstances;
        std::array<RHI::FrameContext, FRAMES_IN_FLIGHT> frameContext;
        std::unique_ptr<RHI::IDescriptorPool>           descriptorPool;
        RHI::DescriptorLayoutCache                      descriptorLayoutCache;

        std::unique_ptr<RHI::ICommandPool> globalCommandpool = nullptr; // Replace it by the framecontext pool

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
        void UpdateUniformBuffers(const void* data, size_t size);

        // Resources

        RHI::Objet*       CreateContext(const RHI::ContextCreateInfo& info);
        Mesh*             CreateMesh(const std::vector<Vertex>& vertices, const std::vector<uint16_t>& indices);
        Material*         CreateMaterial(const char* vertPath, const char* fragPath, size_t _uniformBufferSize);
        MaterialInstance* CreateMaterialInstance(Material& mat);

        void DestroyMesh(Mesh* mesh);
        void DestroyMaterial(Material* mat);
        void DestroyMaterialInstance(MaterialInstance* instance);

    private:

        void RecordCommandBuffer(RHI::ICommandBuffer* cmd);
        void CreateFrameResources(); // framebuffers, commandbuffers, semaphores, fences
};
