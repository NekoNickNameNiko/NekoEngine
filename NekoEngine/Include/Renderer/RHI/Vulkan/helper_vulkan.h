#pragma once

#include <RHI/Include/helper.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_type.h>

namespace RHI
{
    namespace Helper
    {
        inline VkFormat ToVK(Format format)
        {
            switch (format)
            {
                case Format::Undefined:
                    return VK_FORMAT_UNDEFINED;
                case Format::RGBA8_UNORM:
                    return VK_FORMAT_R8G8B8A8_UNORM;
                case Format::RGBA8_SRGB:
                    return VK_FORMAT_R8G8B8A8_SRGB;
                case Format::BGRA8_UNORM:
                    return VK_FORMAT_B8G8R8A8_UNORM;
                case Format::BGRA8_SRGB:
                    return VK_FORMAT_B8G8R8A8_SRGB;
                case Format::RGBA16_FLOAT:
                    return VK_FORMAT_R16G16B16A16_SFLOAT;
                case Format::RGBA32_FLOAT:
                    return VK_FORMAT_R32G32B32A32_SFLOAT;
                case Format::R8_UNORM:
                    return VK_FORMAT_R8_UNORM;
                case Format::RG8_UNORM:
                    return VK_FORMAT_R8G8_UNORM;
                case Format::R16_FLOAT:
                    return VK_FORMAT_R16_SFLOAT;
                case Format::R32_FLOAT:
                    return VK_FORMAT_R32_SFLOAT;
                case Format::D32_FLOAT:
                    return VK_FORMAT_D32_SFLOAT;
                case Format::D24_UNORM_S8_UINT:
                    return VK_FORMAT_D24_UNORM_S8_UINT;
                case Format::D32_FLOAT_S8_UINT:
                    return VK_FORMAT_D32_SFLOAT_S8_UINT;
            }
            assert(false && "Unknown Format");
            return VK_FORMAT_UNDEFINED;
        }

        inline Format FromVK(VkFormat format)
        {
            switch (format)
            {
                case VK_FORMAT_UNDEFINED:
                    return Format::Undefined;
                case VK_FORMAT_R8G8B8A8_UNORM:
                    return Format::RGBA8_UNORM;
                case VK_FORMAT_R8G8B8A8_SRGB:
                    return Format::RGBA8_SRGB;
                case VK_FORMAT_B8G8R8A8_UNORM:
                    return Format::BGRA8_UNORM;
                case VK_FORMAT_B8G8R8A8_SRGB:
                    return Format::BGRA8_SRGB;
                case VK_FORMAT_R16G16B16A16_SFLOAT:
                    return Format::RGBA16_FLOAT;
                case VK_FORMAT_R32G32B32A32_SFLOAT:
                    return Format::RGBA32_FLOAT;
                case VK_FORMAT_R8_UNORM:
                    return Format::R8_UNORM;
                case VK_FORMAT_R8G8_UNORM:
                    return Format::RG8_UNORM;
                case VK_FORMAT_R16_SFLOAT:
                    return Format::R16_FLOAT;
                case VK_FORMAT_R32_SFLOAT:
                    return Format::R32_FLOAT;
                case VK_FORMAT_D32_SFLOAT:
                    return Format::D32_FLOAT;
                case VK_FORMAT_D24_UNORM_S8_UINT:
                    return Format::D24_UNORM_S8_UINT;
                case VK_FORMAT_D32_SFLOAT_S8_UINT:
                    return Format::D32_FLOAT_S8_UINT;
            }
            assert(false && "Unknown Format");
            return Format::Undefined;
        }

        inline VkDescriptorType ToVK(DescriptorType t)
        {
            switch (t)
            {
                case DescriptorType::UniformBuffer:
                    return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
                case DescriptorType::StorageBuffer:
                    return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
                case DescriptorType::CombinedImageSampler:
                    return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                case DescriptorType::Sampler:
                    return VK_DESCRIPTOR_TYPE_SAMPLER;
                case DescriptorType::SampledImage:
                    return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            }
            assert(false);
            return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        }

        inline VkShaderStageFlags ToVK(ShaderStage s)
        {
            uintptr_t v = static_cast<uintptr_t>(s);
            if (v == static_cast<uintptr_t>(ShaderStage::All))
                return VK_SHADER_STAGE_ALL;

            VkShaderStageFlags out = 0;
            if (HasFlag(s, RHI::ShaderStage::Vertex))
                out |= VK_SHADER_STAGE_VERTEX_BIT;
            if (HasFlag(s, RHI::ShaderStage::Fragment))
                out |= VK_SHADER_STAGE_FRAGMENT_BIT;
            if (HasFlag(s, RHI::ShaderStage::Compute))
                out |= VK_SHADER_STAGE_COMPUTE_BIT;
            return out;
        }

        inline VkShaderStageFlagBits ToVKStageBit(ShaderStage s)
        {
            switch (s)
            {
                case ShaderStage::Vertex:
                    return VK_SHADER_STAGE_VERTEX_BIT;
                case ShaderStage::Fragment:
                    return VK_SHADER_STAGE_FRAGMENT_BIT;
                case ShaderStage::Compute:
                    return VK_SHADER_STAGE_COMPUTE_BIT;
                default:
                    break;
            }
            assert(false && "ShaderStage must be a single valid stage");
            return VK_SHADER_STAGE_VERTEX_BIT;
        }

        inline VkBufferUsageFlags ToVK(BufferUsage b)
        {
            VkBufferUsageFlags out = 0;
            uintptr_t          u   = static_cast<uintptr_t>(b);

            if (HasFlag(b, RHI::BufferUsage::Uniform))
                out |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
            if (HasFlag(b, RHI::BufferUsage::Storage))
                out |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
            if (HasFlag(b, RHI::BufferUsage::Index))
                out |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
            if (HasFlag(b, RHI::BufferUsage::Vertex))
                out |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

            return out;
        }

        inline VkImageLayout ToVkLayout(ResourceState s)
        {
            switch (s)
            {
                case ResourceState::Undefined:
                    return VK_IMAGE_LAYOUT_UNDEFINED;
                case ResourceState::RenderTarget:
                    return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
                case ResourceState::Present:
                    return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            }
            assert(false);
            return VK_IMAGE_LAYOUT_UNDEFINED;
        }

    } // namespace Helper
} // namespace RHI
