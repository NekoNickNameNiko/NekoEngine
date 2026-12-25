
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
        NK_COLOR_ATTACHMENT,
        NK_DEPTH_ATTACHMENT,
        NK_SHADER_READ,
        NK_TRANSFER_SRC,
        NK_TRANSFER_DST,
        NK_PRESENT
    };

    enum class Filter
    {
        NK_NEAREST,
        NK_LINEAR
    };
    enum class MipmapMode
    {
        NK_UNDEFINED,
        NK_NEAREST,
        NK_LINEAR
    };
    enum class WrapMode
    {
        NK_REPEAT,
        NK_MIRRORED_REPEAT,
        NK_CLAMP_TO_EDGE,
        NK_CLAMP_TO_BORDER
    };
    enum class TextureType
    {
        NK_TEXTURE_2D,
        NK_TEXTURE_2D_ARRAY,
        NK_TEXTURE_3D,
        NK_TEXTURE_CUBE,
        NK_TEXTURE_CUBE_ARRAY
    };

    enum class TextureUsage : uint32_t
    {
        NK_UNDEFINED        = 0,
        NK_SAMPLED          = 1 << 0,
        NK_COLOR_ATTACHMENT = 1 << 1,
        NK_DEPTH_ATTACHMENT = 1 << 2,
        NK_STORAGE          = 1 << 3,
        NK_TRANSFER_SRC     = 1 << 4,
        NK_TRANSFER_DST     = 1 << 5,
        NK_PRESENT          = 1 << 6
    };

    enum class MemoryProperty : uint32_t
    {
        NK_UNDEFINED     = 0,
        NK_HOST_VISIBLE  = 1 << 0,
        NK_HOST_COHERENT = 1 << 1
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
    // Texture Usage Operators
    // =============================================================================

    inline constexpr TextureUsage operator|(TextureUsage lhs, TextureUsage rhs)
    {
        return static_cast<TextureUsage>(static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs));
    }

    inline constexpr TextureUsage operator^(TextureUsage lhs, TextureUsage rhs)
    {
        return static_cast<TextureUsage>(static_cast<uint32_t>(lhs) ^ static_cast<uint32_t>(rhs));
    }

    inline constexpr TextureUsage operator&(TextureUsage lhs, TextureUsage rhs)
    {
        return static_cast<TextureUsage>(static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs));
    }

    inline constexpr TextureUsage operator~(TextureUsage shader)
    {
        return static_cast<TextureUsage>(~static_cast<uint32_t>(shader));
    }

    inline TextureUsage& operator|=(TextureUsage& lhs, TextureUsage rhs)
    {
        return lhs = lhs | rhs;
    }

    inline TextureUsage& operator&=(TextureUsage& lhs, TextureUsage rhs)
    {
        return lhs = lhs & rhs;
    }

    inline TextureUsage& operator^=(TextureUsage& lhs, TextureUsage rhs)
    {
        return lhs = lhs ^ rhs;
    }

    constexpr bool HasFlag(TextureUsage value, TextureUsage flag)
    {
        return (uint32_t(value) & uint32_t(flag)) != 0;
    }

    // =============================================================================
    // Memory property Stage Operators
    // =============================================================================

    inline constexpr MemoryProperty operator|(MemoryProperty lhs, MemoryProperty rhs)
    {
        return static_cast<MemoryProperty>(static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs));
    }

    inline constexpr MemoryProperty operator^(MemoryProperty lhs, MemoryProperty rhs)
    {
        return static_cast<MemoryProperty>(static_cast<uint32_t>(lhs) ^ static_cast<uint32_t>(rhs));
    }

    inline constexpr MemoryProperty operator&(MemoryProperty lhs, MemoryProperty rhs)
    {
        return static_cast<MemoryProperty>(static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs));
    }

    inline constexpr MemoryProperty operator~(MemoryProperty shader)
    {
        return static_cast<MemoryProperty>(~static_cast<uint32_t>(shader));
    }

    inline MemoryProperty& operator|=(MemoryProperty& lhs, MemoryProperty rhs)
    {
        return lhs = lhs | rhs;
    }

    inline MemoryProperty& operator&=(MemoryProperty& lhs, MemoryProperty rhs)
    {
        return lhs = lhs & rhs;
    }

    inline MemoryProperty& operator^=(MemoryProperty& lhs, MemoryProperty rhs)
    {
        return lhs = lhs ^ rhs;
    }

    constexpr bool HasFlag(MemoryProperty value, MemoryProperty flag)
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
            BufferUsage    usage           = BufferUsage::NK_UNDEFINED;
            MemoryProperty memory          = MemoryProperty::NK_UNDEFINED;
            uint32_t       size            = 0;
            uint32_t       stride          = 0;
            const void*    initialData     = nullptr;
            uint32_t       initialDataSize = 0;
            bool           persistentMap   = false;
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
            DescriptorType type            = DescriptorType::NK_UNIFORM_BUFFER;
            uint32_t       binding         = 0;
            uint32_t       arrayElement    = 0;
            uint32_t       descriptorCount = 1;

            class IBuffer* buffer       = nullptr;
            uint64_t       bufferOffset = 0;
            uint64_t       range        = 0;

            class ITextureView* view    = nullptr;
            class ISampler*     sampler = nullptr;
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

    // =============================================================================
    // Texture Descriptions
    // =============================================================================

    struct TextureDesc
    {
            TextureType  type        = TextureType::NK_TEXTURE_2D;
            Format       format      = Format::NK_RGBA8_UNORM;
            uint32_t     width       = 1;
            uint32_t     height      = 1;
            uint32_t     depth       = 1; // pour 3D
            uint32_t     mipLevels   = 1;
            uint32_t     arrayLayers = 1;
            uint32_t     sampleCount = 1;
            TextureUsage usage       = TextureUsage::NK_SAMPLED;

            const void* initialData     = nullptr;
            uint64_t    initialDataSize = 0;
    };

    struct TextureViewDesc
    {
            uint32_t baseMip    = 0;
            uint32_t mipCount   = 0;
            uint32_t baseLayer  = 0;
            uint32_t layerCount = 0;
            Format   format     = Format::NK_UNDEFINED;
    };

    // =============================================================================
    // Sampler Descriptions
    // =============================================================================

    struct SamplerDesc
    {
            Filter     minFilter        = Filter::NK_LINEAR;
            Filter     magFilter        = Filter::NK_LINEAR;
            MipmapMode mipmapMode       = MipmapMode::NK_LINEAR;
            WrapMode   wrapU            = WrapMode::NK_REPEAT;
            WrapMode   wrapV            = WrapMode::NK_REPEAT;
            WrapMode   wrapW            = WrapMode::NK_REPEAT;
            float      maxLod           = 1000.0f;
            bool       anisotropyEnable = false;
            float      maxAnisotropy    = 1.0f;
            bool       compareEnable    = false;
    };

    // =============================================================================
    // RenderTarget Descriptions
    // =============================================================================

    // TODO : Update to take multiple texture
    struct RenderTargetDesc
    {
            uint32_t width       = 0;
            uint32_t height      = 0;
            Format   colorFormat = Format::NK_BGRA8_SRGB;
            Format   depthFormat = Format::NK_UNDEFINED;
            uint32_t sampleCount = 1;
            // TODO : add missing parameter
    };

} // namespace RHI
