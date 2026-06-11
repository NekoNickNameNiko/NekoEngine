#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_pipeline.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIPipelineVulkan)

namespace RHI
{
    class PipelineVulkan : public IPipeline
    {
            VkPipeline       graphicsPipeline;
            VkPipelineLayout pipelineLayout;

            RHI::IShader*    vertexShader;
            RHI::IShader*    fragmentShader;

        public:

            ~PipelineVulkan() override;

            void Bind(ICommandBuffer* commandBuffer) override;

            void CreatePipeline(IDevice* _device, IRenderPass* renderPass, ISwapchain* swapchain, IDescriptorSetLayout* descriptorSetLayout) override;
            void DestroyPipeline(IDevice* _device) override;

            void SetShader(IShader* vertexShader, IShader* fragmentShader) override;

            PipelineVulkan* Get_API_Vulkan() override { return this; }

            VkPipeline GetVulkanGraphicsPipeline() const { return graphicsPipeline; }

            VkPipelineLayout GetVulkanPipelineLayout() const { return pipelineLayout; }

        private:

            // TODO : Move to a separate file
            VkVertexInputBindingDescription GetBindingDescription();

            std::array<VkVertexInputAttributeDescription, 2> GetAttributeDescriptions();
    };
} // namespace RHI
