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

            virtual void Bind(ICommandBuffer* commandBuffer) = 0;

            virtual void CreatePipeline(IDevice* _device, IRenderPass* renderPass, ISwapchain* swapchain, IDescriptorSetLayout* descriptorSetLayout) = 0;
            virtual void DestroyPipeline(IDevice* _device)                                                                                           = 0;

            virtual void SetShader(IShader* vertexShader, IShader* fragmentShader) = 0;

            virtual PipelineVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
