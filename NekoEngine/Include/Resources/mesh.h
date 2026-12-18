#pragma once

#include <RHI/Include/i_type.h>
#include <vector>
#include <memory>

namespace RHI
{
    class IBuffer;
}

class Mesh
{
        std::vector<RHI::Vertex>   vertex;
        std::vector<uint16_t> indices;

        std::unique_ptr<RHI::IBuffer> vertexBuffer = nullptr;
        std::unique_ptr<RHI::IBuffer> indexBuffer  = nullptr;

        RHI::IndexType indexType = RHI::IndexType::NK_U16; // Default value
    public:

        Mesh()  = default;
        ~Mesh();

        void SetVertex(const std::vector<RHI::Vertex>& _vertices)
        {
            vertex = _vertices;
        }

        void SetIndex(const std::vector<uint16_t>& _indices)
        {
            this->indices = _indices;
        }

        void SetVertexBuffer(std::unique_ptr<RHI::IBuffer> _buffer)
        {
            vertexBuffer = std::move(_buffer);
        }

        void SetIndexBuffer(std::unique_ptr<RHI::IBuffer> _buffer)
        {
            indexBuffer = std::move(_buffer);
        }

        RHI::IndexType GetIndexType() const
        {
            return indexType;
        }

        RHI::IBuffer* GetVertexBuffer() const
        {
            return vertexBuffer.get();
        }

        RHI::IBuffer* GetIndexBuffer() const
        {
            return indexBuffer.get();
        }

        uint32_t GetIndexCount() const
        {
            return static_cast<uint32_t>(indices.size());
        }

        const std::vector<RHI::Vertex>& GetVertices() const
        {
            return vertex;
        }

        const std::vector<uint16_t>& GetIndices() const
        {
            return indices;
        }
};
