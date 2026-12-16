#pragma once

#include <matrix4.h>
#include <vector>

using namespace Math;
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

struct Vertex
{
        Vector2 pos;
        Vector3 color;
};

struct UniformBufferObject
{
        ALIGN16 Matrix4 model;
        ALIGN16 Matrix4 view;
        ALIGN16 Matrix4 proj;
};

static constexpr uint32_t kMaxPushSize = 128; // 128 byte is the smallest size every api can use

// TODO : Extend to index only, other in storage buffer
struct PushConstant
{
        ALIGN16 Matrix4  model;
        ALIGN16 uint32_t materialId;
};

namespace RHI
{
    enum class Result
    {
        Success,
        NeedResize,
        Minimized,
        Error
    };

    enum class RHI_API
    {
        Vulkan,
        None
    };

    enum class Format
    {
        Undefined,

        // color 8 bits
        RGBA8_UNORM,
        RGBA8_SRGB,
        BGRA8_UNORM,
        BGRA8_SRGB,

        // HDR / data
        RGBA16_FLOAT,
        RGBA32_FLOAT,
        R8_UNORM,
        RG8_UNORM,
        R16_FLOAT,
        R32_FLOAT,

        // depth
        D32_FLOAT,
        D24_UNORM_S8_UINT,
        D32_FLOAT_S8_UINT
    };

    enum class DescriptorType
    {
        UniformBuffer,
        StorageBuffer,
        CombinedImageSampler,
        Sampler,
        SampledImage
    };

    enum class ShaderStage : uint32_t
    {
        Vertex   = 1 << 0,
        Fragment = 1 << 1,
        Compute  = 1 << 2,
        All      = 0xFFFFFFFF,
        None     = 0
    };

    inline constexpr ShaderStage operator|(ShaderStage _l, ShaderStage _r)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(_l) | static_cast<uint32_t>(_r));
    }

    inline constexpr ShaderStage operator^(ShaderStage _l, ShaderStage _r)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(_l) ^ static_cast<uint32_t>(_r));
    }

    inline constexpr ShaderStage operator&(ShaderStage _l, ShaderStage _r)
    {
        return static_cast<ShaderStage>(static_cast<uint32_t>(_l) & static_cast<uint32_t>(_r));
    }

    inline constexpr ShaderStage operator~(ShaderStage _shader)
    {
        return static_cast<ShaderStage>(~static_cast<uint32_t>(_shader));
    }

    inline ShaderStage& operator|=(ShaderStage& _l, ShaderStage _r)
    {
        _l = _l | _r;
        return _l;
    }

    inline ShaderStage& operator&=(ShaderStage& _l, ShaderStage _r)
    {
        _l = _l & _r;
        return _l;
    }

    inline ShaderStage& operator^=(ShaderStage& _l, ShaderStage _r)
    {
        _l = _l ^ _r;
        return _l;
    }

    constexpr bool HasFlag(ShaderStage _v, ShaderStage _f)
    {
        return (uint32_t(_v) & uint32_t(_f)) != 0;
    }

    enum class BufferUsage : uint32_t
    {
        Undefined = 0,
        Vertex    = 1 << 0,
        Index     = 1 << 1,
        Uniform   = 1 << 2,
        Storage   = 1 << 3
    };

    constexpr bool HasFlag(BufferUsage _v, BufferUsage _f)
    {
        return (uint32_t(_v) & uint32_t(_f)) != 0;
    }

    struct BufferDesc
    {
            BufferUsage type = BufferUsage::Undefined;
            const void* data = nullptr;
            uint32_t    size = 0;
    };

    enum class ShaderType
    {
        Vertex,
        Fragment,
        Undefined
    };

    struct ShaderDesc
    {
            std::string entryPoint = "main";
            std::string shaderPath;
            ShaderStage stage = ShaderStage::None;
            ShaderType  type  = ShaderType::Undefined;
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

    enum class IndexType : int
    {
        U16 = 0,
        U32
    };

    enum class ResourceState
    {
        Undefined,
        RenderTarget,
        Present
    };

    struct DescriptorWrite
    {
            class IUniformBuffer* buffer          = nullptr;
            DescriptorType        type            = RHI::DescriptorType::UniformBuffer;
            uint64_t              bufferOffset    = 0;
            uint64_t              range           = 0;
            uint32_t              binding         = 0;
            uint32_t              arrayElement    = 0;
            uint32_t              descriptorCount = 1;
    };

    struct DescriptorWriteList
    {
            std::vector<DescriptorWrite> writes;
    };

    struct DescriptorBinding
    {
            uint32_t       binding = 0;
            DescriptorType type    = DescriptorType::UniformBuffer;
            uint32_t       count   = 1;
            ShaderStage    stages  = ShaderStage::All;

            bool operator==(const DescriptorBinding& _other) const
            {
                return binding == _other.binding && type == _other.type && count == _other.count && stages == _other.stages;
            }

            bool operator!=(const DescriptorBinding& _other) const
            {
                return binding != _other.binding || type != _other.type || count != _other.count || stages != _other.stages;
            }
    };

    struct DescriptorSetLayoutDesc
    {
            std::vector<DescriptorBinding> bindings;

            bool operator==(const DescriptorSetLayoutDesc& _other) const
            {
                if (bindings.size() != _other.bindings.size())
                    return false;
                for (size_t i = 0; i < bindings.size(); ++i)
                {
                    if (bindings[i] != _other.bindings[i])
                        return false;
                }
                return true;
            };
    };

    inline void HashCombine(size_t& seed, size_t v)
    {
        seed ^= v + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
    }

    struct DescriptorSetLayoutDescHash
    {
            size_t operator()(const DescriptorSetLayoutDesc& d) const
            {
                size_t h = 0;
                for (const auto& b : d.bindings)
                {
                    HashCombine(h, b.binding);
                    HashCombine(h, static_cast<size_t>(b.type));
                    HashCombine(h, b.count);
                    HashCombine(h, static_cast<size_t>(b.stages));
                }
                return h;
            }
    };

    struct GraphicsPipelineDesc
    {
            class IShader*              vertexShader;
            class IShader*              fragmentShader;
            class IDescriptorSetLayout* layout;
            std::vector<Format>         colorFormats;
            Format                      depthFormat   = Format::Undefined;
            Format                      stencilFormat = Format::Undefined;
            // VertexLayout vertexLayout;
            // TODO : blend, depth test, cull mode, topologie...
    };
} // namespace RHI
