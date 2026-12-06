#pragma once
#include <optional>
#include <RHI/Include/i_type.h>

namespace RHI
{
    class IDevice;
    class ICommandPool;
    class CommandBufferVulkan;

    struct RenderingAttachment
    {
             class ITexture* target;
             //LoadOp     loadOp;
             //StoreOp    storeOp;
             Math::Vector4 clear{ 0,0,0,0 };
    };

    struct RenderingDesc
    {
            std::vector<RenderingAttachment>   colors;
            std::optional<RenderingAttachment> depth;
            uint32_t                           width, height;
    };

    class ICommandBuffer
    {
        public:

            virtual ~ICommandBuffer() = default;

            virtual void Begin() = 0;
            virtual void End()   = 0;
            virtual void Reset() = 0;

            virtual void BeginRendering(const RenderingDesc& desc) = 0;
            virtual void EndRendering()                            = 0;

            // Synchronisation
            virtual void TransitionTexture(class ITexture* _texture, ResourceState _from, ResourceState _to) = 0;

            virtual void BindPipeline(class IPipeline* _pipeline)                                                       = 0;
            virtual void BindVertexBuffer(class IBuffer* _buffer, uint32_t _slot = 0, uint64_t _offset = 0)             = 0;
            virtual void BindIndexBuffer(class IBuffer* _buffer, IndexType _type, uint64_t _offset = 0)                 = 0;
            virtual void SetViewport(const RHI::Viewport& _viewport)                                                    = 0;
            virtual void SetScissor(const RHI::Rect& _rect)                                                             = 0;
            virtual void BindDescriptorSet(class IDescriptorSet* set, class IPipeline* pipeline, uint32_t setIndex = 0) = 0;
            virtual void Draw(uint32_t _vertexCount, uint32_t _instanceCount = 1)                                       = 0;
            virtual void DrawIndexed(uint32_t _indexCount, uint32_t _instanceCount = 1)                                 = 0;
    };
} // namespace RHI
