#pragma once

#include <RHI/Include/i_sampler.h>

struct VkSampler_T;

namespace RHI
{
	class SamplerVulkan : public ISampler
	{
            VkSampler_T* handle;

			class DeviceVulkan& device;
            SamplerDesc  samplerDesc;
		public:

            explicit SamplerVulkan(class DeviceVulkan& _device,const SamplerDesc& _desc);
            ~SamplerVulkan() override;

			VkSampler_T* GetHandle();
	};
}