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

            class DeviceVulkan& device;
        public:
            explicit PipelineVulkan(class DeviceVulkan& _device , const GraphicsPipelineDesc& _graphicsPipelineDesc);
            ~PipelineVulkan() override;

            VkPipeline GetGraphics() const { return graphicsPipeline; }

            VkPipelineLayout GetLayout() const { return pipelineLayout; }

        private:

            // TODO : Move to a separate file
            VkVertexInputBindingDescription GetBindingDescription();

            std::array<VkVertexInputAttributeDescription, 2> GetAttributeDescriptions();
    };
} // namespace RHI
