
#pragma once

// =============================================================================
// Includes
// =============================================================================

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

#include <matrix4.h>

// =============================================================================
// Alignment
// =============================================================================

#define FORCE_ALIGNED_TYPES

#ifdef FORCE_ALIGNED_TYPES
#define ALIGN16 alignas(16)
#define ALIGN8 alignas(8)
#define ALIGN4 alignas(4)
#else
#define ALIGN16
#define ALIGN8
#define ALIGN4
#endif

// =============================================================================
// Global GPU Structures
// =============================================================================

struct UniformBufferObject
{
        ALIGN16 Math::Matrix4 model;
        ALIGN16 Math::Matrix4 view;
        ALIGN16 Math::Matrix4 proj;
};

static constexpr uint32_t kMaxPushSize = 128;

// TODO: Extend to index only, other data in storage buffer.
struct PushConstant
{
        ALIGN16 Math::Matrix4 model;
        ALIGN16 uint32_t      materialId;
};

// =============================================================================
// Rendering Hardware Interface
// =============================================================================

namespace RHI
{

    // =============================================================================
    // Result & API
    // =============================================================================

    enum class Result
    {
        NK_SUCCESS,
        NK_NEED_RESIZE,
        NK_MINIMIZED,
        NK_ERROR
    };

    enum class RHI_API
    {
        NK_VULKAN,
        NK_NONE
    };

    // =============================================================================
    // Basic Types
    // =============================================================================

    struct Vertex
    {
            Math::Vector2 pos;
            Math::Vector3 color;
    };

    struct Viewport
    {
            float x, y;
            float width, height;
            float minDepth, maxDepth;
    };

    struct Rect
    {
            uint32_t x, y;
            uint32_t width, height;
    };

    // =============================================================================
    // Enums - Rasterization
    // =============================================================================

    enum class PolygoneMode
    {
        NK_FILL,
        NK_LINE,
        NK_POINT
    };

    enum class CullMode
    {
        None,
        NK_FRONT,
        NK_BACK,
        NK_FRONT_BACK
    };

    enum class FrontFace
    {
        NK_COUNTER_CLOCKWISE,
        NK_CLOCKWISE
    };

    struct RasterizerDesc
    {
            bool         depthClamp              = false;
            bool         rasterizerDiscard       = false;
            PolygoneMode polygonMode             = PolygoneMode::NK_LINE;
            float        lineWidth               = 1.f;
            CullMode     cullMode                = CullMode::NK_FRONT;
            FrontFace    frontFace               = FrontFace::NK_COUNTER_CLOCKWISE;
            bool         depthBiasEnable         = false;
            float        depthBiasConstantFactor = 0.f;
            float        depthBiasClamp          = 0.f;
            float        depthBiasSlopeFactor    = 0.f;
    };

    // =============================================================================
    // Enums - Formats
    // =============================================================================

    enum class Format
    {
        NK_UNDEFINED,

        // Color - 8 bits
        NK_RGBA8_UNORM,
        NK_RGBA8_SRGB,
        NK_BGRA8_UNORM,
        NK_BGRA8_SRGB,

        // HDR / Data
        NK_RGBA16_FLOAT,
        NK_RGBA32_FLOAT,
        NK_R8_UNORM,
        NK_RG8_UNORM,
        NK_R16_FLOAT,
        NK_R32_FLOAT,

        // Depth
        NK_D32_FLOAT,
        NK_D24_UNORM_S8_UINT,
        NK_D32_FLOAT_S8_UINT
    };

    enum class IndexType : int
    {
        NK_U16 = 0,
        NK_U32
    };

    enum class VertexFormat
    {
        NK_FLOAT,  // R32
        NK_FLOAT2, // R32G32
        NK_FLOAT3, // R32G32B32
        NK_FLOAT4, // R32G32B32A32
        NK_INT,    // R32_SINT
        NK_INT2,
        NK_UBYTE4NORM // R8G8B8A8_UNORM
    };

    enum class VertexInputRate
    {
        NK_PER_VERTEX,
        NK_PER_INSTANCE
    };

    // =============================================================================
    // Enums - Resources
    // =============================================================================

    enum class BufferUsage : uint32_t
    {
        NK_UNDEFINED = 0,
        NK_VERTEX    = 1 << 0,
        NK_INDEX     = 1 << 1,
        NK_UNIFORM   = 1 << 2,
        NK_STORAGE   = 1 << 3
    };

    enum class DescriptorType
    {
        NK_UNIFORM_BUFFER,
        NK_STORAGE_BUFFER,
        NK_COMBINED_IMAGE_SAMPLER,
        NK_SAMPLER,
        NK_SAMPLED_IMAGE
    };

    enum class ResourceState
    {
        NK_UNDEFINED,
        NK_RENDER_TARGET,
        NK_PRESENT
    };

    // =============================================================================
    // Enums - Shaders
    // =============================================================================

    enum class ShaderStage : uint32_t
    {
        NK_VERTEX   = 1 << 0,
        NK_FRAGMENT = 1 << 1,
        NK_COMPUTE  = 1 << 2,
        NK_ALL      = 0xFFFFFFFF,
        NK_NONE     = 0
    };

    enum class ShaderType
    {
        NK_VERTEX,
        NK_FRAGMENT,
        NK_UNDEFINED
    };

    // =============================================================================
    // Shader Stage Operators
    // =============================================================================

    inline constexpr ShaderStage operator|(ShaderStage lhs, ShaderStage rhs)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs));
    }

    inline constexpr ShaderStage operator^(ShaderStage lhs, ShaderStage rhs)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(lhs) ^ static_cast<uint32_t>(rhs));
    }

    inline constexpr ShaderStage operator&(ShaderStage lhs, ShaderStage rhs)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs));
    }

    inline constexpr ShaderStage operator~(ShaderStage shader)
    {
        return static_cast<ShaderStage>(~static_cast<uint32_t>(shader));
    }

    inline ShaderStage& operator|=(ShaderStage& lhs, ShaderStage rhs)
    {
        return lhs = lhs | rhs;
    }

    inline ShaderStage& operator&=(ShaderStage& lhs, ShaderStage rhs)
    {
        return lhs = lhs & rhs;
    }

    inline ShaderStage& operator^=(ShaderStage& lhs, ShaderStage rhs)
    {
        return lhs = lhs ^ rhs;
    }

    constexpr bool HasFlag(ShaderStage value, ShaderStage flag)
    {
        return (uint32_t(value) & uint32_t(flag)) != 0;
    }

    // =============================================================================
    // Buffer Usage Operators / Helpers
    // =============================================================================

    constexpr bool HasFlag(BufferUsage value, BufferUsage flag)
    {
        return (uint32_t(value) & uint32_t(flag)) != 0;
    }

    // =============================================================================
    // Buffer Descriptions
    // =============================================================================

    struct BufferDesc
    {
            BufferUsage type = BufferUsage::NK_UNDEFINED;
            const void* data = nullptr;
            uint32_t    size = 0;
    };

    // =============================================================================
    // Shader Descriptions
    // =============================================================================

    struct ShaderDesc
    {
            std::string entryPoint = "main";
            std::string shaderPath;
            ShaderStage stage = ShaderStage::NK_NONE;
            ShaderType  type  = ShaderType::NK_UNDEFINED;
    };

    // =============================================================================
    // Vertex Input
    // =============================================================================

    struct VertexBinding
    {
            uint32_t        binding   = 0;
            uint32_t        stride    = 0;
            VertexInputRate inputRate = VertexInputRate::NK_PER_VERTEX;
    };

    struct VertexAttribute
    {
            uint32_t     location = 0;
            uint32_t     binding  = 0;
            VertexFormat format   = VertexFormat::NK_FLOAT3;
            uint32_t     offset   = 0;
    };

    struct VertexLayout
    {
            std::vector<VertexBinding>   bindings;
            std::vector<VertexAttribute> attributes;
    };

    // Use it as default Vertex layout.
    inline VertexLayout DefaultVertexLayout()
    {
        VertexLayout layout;

        layout.bindings.push_back({ 0, sizeof(Vertex), VertexInputRate::NK_PER_VERTEX });

        layout.attributes.push_back({ 0, 0, VertexFormat::NK_FLOAT2, offsetof(Vertex, pos) });

        layout.attributes.push_back({ 1, 0, VertexFormat::NK_FLOAT3, offsetof(Vertex, color) });

        return layout;
    }

    // =============================================================================
    // Descriptor Sets
    // =============================================================================

    struct DescriptorWrite
    {
            class IUniformBuffer* buffer = nullptr;
            DescriptorType        type   = DescriptorType::NK_UNIFORM_BUFFER;

            uint64_t bufferOffset = 0;
            uint64_t range        = 0;

            uint32_t binding         = 0;
            uint32_t arrayElement    = 0;
            uint32_t descriptorCount = 1;
    };

    struct DescriptorWriteList
    {
            std::vector<DescriptorWrite> writes;
    };

    struct DescriptorBinding
    {
            uint32_t       binding = 0;
            DescriptorType type    = DescriptorType::NK_UNIFORM_BUFFER;
            uint32_t       count   = 1;
            ShaderStage    stages  = ShaderStage::NK_ALL;

            bool operator==(const DescriptorBinding& other) const
            {
                return binding == other.binding && type == other.type && count == other.count && stages == other.stages;
            }

            bool operator!=(const DescriptorBinding& other) const
            {
                return !(*this == other);
            }
    };

    struct DescriptorSetLayoutDesc
    {
            std::vector<DescriptorBinding> bindings;

            bool operator==(const DescriptorSetLayoutDesc& other) const
            {
                if (bindings.size() != other.bindings.size())
                    return false;

                for (size_t i = 0; i < bindings.size(); ++i)
                {
                    if (bindings[i] != other.bindings[i])
                        return false;
                }

                return true;
            }
    };

    // =============================================================================
    // Descriptor Set Layout Hashing
    // =============================================================================

    inline void HashCombine(size_t& seed, size_t value)
    {
        seed ^= value + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
    }

    struct DescriptorSetLayoutDescHash
    {
            size_t operator()(const DescriptorSetLayoutDesc& desc) const
            {
                size_t hash = 0;

                for (const auto& binding : desc.bindings)
                {
                    HashCombine(hash, binding.binding);
                    HashCombine(hash, static_cast<size_t>(binding.type));
                    HashCombine(hash, binding.count);
                    HashCombine(hash, static_cast<size_t>(binding.stages));
                }

                return hash;
            }
    };

    // =============================================================================
    // Pipeline Descriptions
    // =============================================================================

    struct GraphicsPipelineDesc
    {
            class IShader*              vertexShader;
            class IShader*              fragmentShader;
            class IDescriptorSetLayout* layout;

            std::vector<Format> colorFormats;

            Format depthFormat   = Format::NK_UNDEFINED;
            Format stencilFormat = Format::NK_UNDEFINED;

            VertexLayout   vertexLayout;
            RasterizerDesc rasterizerDesc;
    };

} // namespace RHI
