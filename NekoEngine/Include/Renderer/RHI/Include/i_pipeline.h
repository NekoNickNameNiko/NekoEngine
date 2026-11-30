#pragma once

#include <RHI/Include/i_type.h>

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
	};
} // namespace RHI
