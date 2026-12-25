#pragma once

#include <RHI/Include/helper.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_type.h>

namespace RHI
{
    namespace Helper
    {
        inline VkFormat ToVK(Format _format)
        {
            switch (_format)
            {
                case Format::NK_UNDEFINED:
                    return VK_FORMAT_UNDEFINED;
                case Format::NK_RGBA8_UNORM:
                    return VK_FORMAT_R8G8B8A8_UNORM;
                case Format::NK_RGBA8_SRGB:
                    return VK_FORMAT_R8G8B8A8_SRGB;
                case Format::NK_BGRA8_UNORM:
                    return VK_FORMAT_B8G8R8A8_UNORM;
                case Format::NK_BGRA8_SRGB:
                    return VK_FORMAT_B8G8R8A8_SRGB;
                case Format::NK_RGBA16_FLOAT:
                    return VK_FORMAT_R16G16B16A16_SFLOAT;
                case Format::NK_RGBA32_FLOAT:
                    return VK_FORMAT_R32G32B32A32_SFLOAT;
                case Format::NK_R8_UNORM:
                    return VK_FORMAT_R8_UNORM;
                case Format::NK_RG8_UNORM:
                    return VK_FORMAT_R8G8_UNORM;
                case Format::NK_R16_FLOAT:
                    return VK_FORMAT_R16_SFLOAT;
                case Format::NK_R32_FLOAT:
                    return VK_FORMAT_R32_SFLOAT;
                case Format::NK_D32_FLOAT:
                    return VK_FORMAT_D32_SFLOAT;
                case Format::NK_D24_UNORM_S8_UINT:
                    return VK_FORMAT_D24_UNORM_S8_UINT;
                case Format::NK_D32_FLOAT_S8_UINT:
                    return VK_FORMAT_D32_SFLOAT_S8_UINT;
            }
            assert(false && "Unknown Format");
            return VK_FORMAT_UNDEFINED;
        }

        inline VkFormat ToVK(VertexFormat _format)
        {
            switch (_format)
            {
                case VertexFormat::NK_FLOAT:
                    return VK_FORMAT_R32_SFLOAT;
                case VertexFormat::NK_FLOAT2:
                    return VK_FORMAT_R32G32_SFLOAT;
                case VertexFormat::NK_FLOAT3:
                    return VK_FORMAT_R32G32B32_SFLOAT;
                case VertexFormat::NK_FLOAT4:
                    return VK_FORMAT_R32G32B32A32_SFLOAT;
                case VertexFormat::NK_INT:
                    return VK_FORMAT_R32_SINT;
                case VertexFormat::NK_INT2:
                    return VK_FORMAT_R32G32_SINT;
                case VertexFormat::NK_UBYTE4NORM:
                    return VK_FORMAT_R8G8B8A8_UNORM;
            }
            return VK_FORMAT_UNDEFINED;
        }

        inline VkVertexInputRate ToVK(VertexInputRate _format)
        {
            switch (_format)
            {
                case VertexInputRate::NK_PER_INSTANCE:
                    return VK_VERTEX_INPUT_RATE_INSTANCE;
                case VertexInputRate::NK_PER_VERTEX:
                    return VK_VERTEX_INPUT_RATE_VERTEX;
            }
            assert(false && "Unknown Format");
            return VK_VERTEX_INPUT_RATE_MAX_ENUM;
        }

        inline VkPolygonMode ToVK(PolygoneMode _format)
        {
            switch (_format)
            {
                case PolygoneMode::NK_FILL:
                    return VkPolygonMode::VK_POLYGON_MODE_FILL;
                case PolygoneMode::NK_LINE:
                    return VkPolygonMode::VK_POLYGON_MODE_LINE;
                case PolygoneMode::NK_POINT:
                    return VkPolygonMode::VK_POLYGON_MODE_POINT;
            }
            assert(false && "Unknown Format");
            return VK_POLYGON_MODE_MAX_ENUM;
        }

        inline VkFilter ToVK(Filter _format)
        {
            switch (_format)
            {
                case Filter::NK_NEAREST:
                    return VK_FILTER_NEAREST;
                case Filter::NK_LINEAR:
                    return VK_FILTER_LINEAR;
            }
            assert(false && "Unknown Format");
            return VK_FILTER_MAX_ENUM;
        }

        inline VkSamplerMipmapMode ToVK(MipmapMode _format)
        {
            switch (_format)
            {
                case MipmapMode::NK_NEAREST:
                    return VK_SAMPLER_MIPMAP_MODE_NEAREST;
                case MipmapMode::NK_LINEAR:
                    return VK_SAMPLER_MIPMAP_MODE_LINEAR;
            }
            assert(false && "Unknown Format");
            return VK_SAMPLER_MIPMAP_MODE_MAX_ENUM;
        }

        inline VkSamplerAddressMode ToVK(WrapMode _format)
        {
            switch (_format)
            {
                case WrapMode::NK_REPEAT:
                    return VK_SAMPLER_ADDRESS_MODE_REPEAT;
                case WrapMode::NK_MIRRORED_REPEAT:
                    return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
                case WrapMode::NK_CLAMP_TO_EDGE:
                    return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
                case WrapMode::NK_CLAMP_TO_BORDER:
                    return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
            }
            assert(false && "Unknown Format");
            return VK_SAMPLER_ADDRESS_MODE_MAX_ENUM;
        }

        inline Format FromVK(VkFormat _format)
        {
            switch (_format)
            {
                case VK_FORMAT_UNDEFINED:
                    return Format::NK_UNDEFINED;
                case VK_FORMAT_R8G8B8A8_UNORM:
                    return Format::NK_RGBA8_UNORM;
                case VK_FORMAT_R8G8B8A8_SRGB:
                    return Format::NK_RGBA8_SRGB;
                case VK_FORMAT_B8G8R8A8_UNORM:
                    return Format::NK_BGRA8_UNORM;
                case VK_FORMAT_B8G8R8A8_SRGB:
                    return Format::NK_BGRA8_SRGB;
                case VK_FORMAT_R16G16B16A16_SFLOAT:
                    return Format::NK_RGBA16_FLOAT;
                case VK_FORMAT_R32G32B32A32_SFLOAT:
                    return Format::NK_RGBA32_FLOAT;
                case VK_FORMAT_R8_UNORM:
                    return Format::NK_R8_UNORM;
                case VK_FORMAT_R8G8_UNORM:
                    return Format::NK_RG8_UNORM;
                case VK_FORMAT_R16_SFLOAT:
                    return Format::NK_R16_FLOAT;
                case VK_FORMAT_R32_SFLOAT:
                    return Format::NK_R32_FLOAT;
                case VK_FORMAT_D32_SFLOAT:
                    return Format::NK_D32_FLOAT;
                case VK_FORMAT_D24_UNORM_S8_UINT:
                    return Format::NK_D24_UNORM_S8_UINT;
                case VK_FORMAT_D32_SFLOAT_S8_UINT:
                    return Format::NK_D32_FLOAT_S8_UINT;
            }
            assert(false && "Unknown Format");
            return Format::NK_UNDEFINED;
        }

        inline VkDescriptorType ToVK(DescriptorType _format)
        {
            switch (_format)
            {
                case DescriptorType::NK_UNIFORM_BUFFER:
                    return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
                case DescriptorType::NK_STORAGE_BUFFER:
                    return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
                case DescriptorType::NK_COMBINED_IMAGE_SAMPLER:
                    return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                case DescriptorType::NK_SAMPLER:
                    return VK_DESCRIPTOR_TYPE_SAMPLER;
                case DescriptorType::NK_SAMPLED_IMAGE:
                    return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            }
            assert(false);
            return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        }

        inline VkShaderStageFlags ToVK(ShaderStage _format)
        {
            uint32_t v = static_cast<uint32_t>(_format);
            if (v == static_cast<uint32_t>(ShaderStage::NK_ALL))
                return VK_SHADER_STAGE_ALL;

            VkShaderStageFlags out = 0;
            if (HasFlag(_format, RHI::ShaderStage::NK_VERTEX))
                out |= VK_SHADER_STAGE_VERTEX_BIT;
            if (HasFlag(_format, RHI::ShaderStage::NK_FRAGMENT))
                out |= VK_SHADER_STAGE_FRAGMENT_BIT;
            if (HasFlag(_format, RHI::ShaderStage::NK_COMPUTE))
                out |= VK_SHADER_STAGE_COMPUTE_BIT;
            return out;
        }

        inline VkShaderStageFlagBits ToVKStageBit(ShaderStage _format)
        {
            switch (_format)
            {
                case ShaderStage::NK_VERTEX:
                    return VK_SHADER_STAGE_VERTEX_BIT;
                case ShaderStage::NK_FRAGMENT:
                    return VK_SHADER_STAGE_FRAGMENT_BIT;
                case ShaderStage::NK_COMPUTE:
                    return VK_SHADER_STAGE_COMPUTE_BIT;
                default:
                    break;
            }
            assert(false && "ShaderStage must be a single valid stage");
            return VK_SHADER_STAGE_VERTEX_BIT;
        }

        inline VkBufferUsageFlags ToVK(BufferUsage _format)
        {
            VkBufferUsageFlags out = 0;
            uint32_t           u   = static_cast<uint32_t>(_format);

            if (HasFlag(_format, RHI::BufferUsage::NK_UNIFORM))
                out |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
            if (HasFlag(_format, RHI::BufferUsage::NK_STORAGE))
                out |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
            if (HasFlag(_format, RHI::BufferUsage::NK_INDEX))
                out |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
            if (HasFlag(_format, RHI::BufferUsage::NK_VERTEX))
                out |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

            return out;
        }

        inline VkImageLayout ToVkLayout(ResourceState _format)
        {
            switch (_format)
            {
                case ResourceState::NK_UNDEFINED:
                    return VK_IMAGE_LAYOUT_UNDEFINED;
                case ResourceState::NK_COLOR_ATTACHMENT:
                    return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
                case ResourceState::NK_PRESENT:
                    return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            }
            assert(false);
            return VK_IMAGE_LAYOUT_UNDEFINED;
        }

    } // namespace Helper
} // namespace RHI
