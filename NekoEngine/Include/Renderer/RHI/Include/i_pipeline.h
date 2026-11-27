#pragma once

namespace RHI
{
	class PipelineVulkan;
	class IDevice;
	class IShader;
	class IRenderPass;
	class ISwapchain;
	class ICommandBuffer;
	class IDescriptorSetLayout;

	class IPipeline
	{
	public:

		virtual ~IPipeline() = default;

		virtual void Bind(ICommandBuffer* _commandBuffer) = 0;

		virtual void CreatePipeline(IDevice* _device, IRenderPass* _renderPass, ISwapchain* _swapchain, IDescriptorSetLayout* _descriptorSetLayout) = 0;
		virtual void DestroyPipeline(IDevice* _device) = 0;

		virtual void SetShader(IShader* _vertexShader, IShader* _fragmentShader) = 0;

		virtual PipelineVulkan* Get_API_Vulkan() { return nullptr; }
	};
} // namespace RHI
