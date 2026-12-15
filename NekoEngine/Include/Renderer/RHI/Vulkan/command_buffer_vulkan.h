#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_command_buffer.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHICommandBufferVulkan)

struct VkCommandBuffer_T;

namespace RHI
{
    class CommandBufferVulkan : public ICommandBuffer
    {

            VkCommandBuffer_T* commandBuffer;

            uint8_t m_pushData[kMaxPushSize];

            class PipelineVulkan* pipeline          = nullptr;
            uint32_t              constantPushSize  = 0;
            bool                  constantPushDirty = true;

        public:

            explicit CommandBufferVulkan(class DeviceVulkan& _device, class CommandPoolVulkan& _commandPool);
            ~CommandBufferVulkan() = default;

            void Begin() override;
            void End() override;
            void Reset() override;

            void BeginRendering(const RenderingDesc& desc) override;
            void EndRendering() override;

            void TransitionTexture(class ITexture* _texture, ResourceState _from, ResourceState _to) override;

            void BindPipeline(class IPipeline* _pipeline) override;
            void BindVertexBuffer(class IBuffer* _buffer, uint32_t _slot = 0, uint64_t _offset = 0) override;
            void BindIndexBuffer(class IBuffer* _buffer, IndexType _type, uint64_t _offset = 0) override;
            void BindDescriptorSet(class IDescriptorSet* _set, class IPipeline* _pipeline, uint32_t _setIndex = 0) override;

            void SetViewport(const RHI::Viewport& _viewport) override;
            void SetScissor(const RHI::Rect& _rect) override;
            void SetPushConstants(const void* _data, uint32_t _size) override;

            void Draw(uint32_t _vertexCount, uint32_t _instanceCount = 1) override;
            void DrawIndexed(uint32_t _indexCount, uint32_t _instanceCount = 1) override;

            VkCommandBuffer_T* GetHandle() const
            {
                return commandBuffer;
            }

        private:

            void FlushState();
    };
} // namespace RHI
