#pragma once

#include <RHI/Include/i_type.h>
#include <vector>

namespace RHI
{
    class IBuffer;
}

class Mesh
{
        std::vector<Vertex>   vertex;
        std::vector<uint16_t> indices;

        RHI::IBuffer* vertexBuffer = nullptr;
        RHI::IBuffer* indexBuffer  = nullptr;

        RHI::IndexType indexType = RHI::IndexType::U16; // Default value
    public:

        Mesh()  = default;
        ~Mesh() = default;

        void SetVertex(const std::vector<Vertex>& vertices)
        {
            vertex = vertices;
        }

        void SetIndex(const std::vector<uint16_t>& indices)
        {
            this->indices = indices;
        }

        void SetVertexBuffer(RHI::IBuffer* buffer)
        {
            vertexBuffer = buffer;
        }

        void SetIndexBuffer(RHI::IBuffer* buffer)
        {
            indexBuffer = buffer;
        }

        RHI::IndexType GetIndexType() const
        {
            return indexType;
        }

        RHI::IBuffer* GetVertexBuffer() const
        {
            return vertexBuffer;
        }

        RHI::IBuffer* GetIndexBuffer() const
        {
            return indexBuffer;
        }

        uint32_t GetIndexCount() const
        {
            return static_cast<uint32_t>(indices.size());
        }

        const std::vector<Vertex>& GetVertices() const
        {
            return vertex;
        }

        const std::vector<uint16_t>& GetIndices() const
        {
            return indices;
        }
};
