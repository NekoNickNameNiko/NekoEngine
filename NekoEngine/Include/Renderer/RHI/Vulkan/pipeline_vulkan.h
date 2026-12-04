#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_pipeline.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIPipelineVulkan)

struct VkPipeline_T;
struct VkPipelineLayout_T;
struct VkVertexInputBindingDescription;
struct VkVertexInputAttributeDescription;

namespace RHI
{
    class PipelineVulkan : public IPipeline
    {
            VkPipeline_T*       graphicsPipeline = nullptr;
            VkPipelineLayout_T* pipelineLayout   = nullptr;

            class DeviceVulkan& device;

        public:

            explicit PipelineVulkan(class DeviceVulkan& _device, const GraphicsPipelineDesc& _graphicsPipelineDesc);
            ~PipelineVulkan() override;

            VkPipeline_T* GetGraphics() const
            {
                return graphicsPipeline;
            }

            VkPipelineLayout_T* GetLayout() const
            {
                return pipelineLayout;
            }

        private:

            // TODO : Move to a separate file
            VkVertexInputBindingDescription GetBindingDescription();

            std::array<VkVertexInputAttributeDescription, 2> GetAttributeDescriptions();
    };
} // namespace RHI
