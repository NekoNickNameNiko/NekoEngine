#pragma once

#include <vector>

#include <RHI/Include/i_type.h>
#include <RHI/Include/i_render_hardware_interface.h>
#include <Logs/log_macro.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRenderer)

class Mesh;
class MeshRenderer;
class Material;
class MaterialInstance;

namespace RHI
{
	struct Objet
	{
		MaterialInstance* materialInstance;
		MeshRenderer* mesh;
		std::vector<RHI::IDescriptorSet*> descriptorSets;

		void Bind(RHI::ICommandBuffer* cmd, uint32_t frameIndex) const;

		void Draw(RHI::ICommandBuffer* cmd) const;
	};

	struct ContextCreateInfo
	{
		MaterialInstance* materialInstance;
		MeshRenderer* mesh;
	};
} // namespace RHI

class Renderer
{
	RHI::IRenderHardwareInterface* rhi;
	RHI::IInstance* instance;
	RHI::ISurface* surface;
	RHI::IDevice* device;
	RHI::ISwapchain* swapchain;
	RHI::IRenderPass* renderpass;
	std::vector<RHI::Objet*> renderedInstances;
	std::vector<RHI::IFramebuffer*> framebuffers;
	RHI::ICommandPool* commandPool;
	std::vector<RHI::ICommandBuffer*> commandBuffers;
	RHI::IDescriptorPool* descriptorPool;
	std::vector<RHI::IFence*> inFlightFences;
	std::vector<RHI::ISemaphore*> submit_semaphores;
	std::vector<RHI::ISemaphore*> acquire_semaphores;

	uint32_t currentFrame = 0;
	bool framebufferResized = false;

	void* window;

public:

	void Init(void* _window, RHI::RHI_API _api);

	void Finalize();
	void DrawFrame();

	void WaitIdle();

	// Resize
	void OnResize() { framebufferResized = true; }

	void CleanupFrames();
	void RecreateFrames();

	void Shutdown();
	void UpdateUniformBuffers(const void* data, size_t size);

	// Resources

	RHI::Objet* CreateContext(const RHI::ContextCreateInfo& info);
	RHI::IPipeline* CompilePipeline(RHI::IShader* vert, RHI::IShader* frag, RHI::IPipeline* pipeline, RHI::IDescriptorSetLayout* descriptorSetLayout);
	Mesh* CreateMesh(const std::vector<Vertex>& vertices, const std::vector<uint16_t>& indices);
	Material* CreateMaterial(const char* vertPath, const char* fragPath, size_t _uniformBufferSize);
	MaterialInstance* CreateMaterialInstance(Material& mat);

	void DestroyMesh(Mesh* mesh);
	void DestroyMaterial(Material* mat);
	void DestroyMaterialInstance(MaterialInstance* instance);

private:

	void RecordCommandBuffer(RHI::ICommandBuffer* cmd, uint32_t imageIndex);
	void CreateFrameResources(); // framebuffers, commandbuffers, semaphores, fences
};
