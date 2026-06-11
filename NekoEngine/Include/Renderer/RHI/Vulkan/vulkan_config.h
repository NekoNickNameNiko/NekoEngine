#pragma once
#include <array>

inline constexpr bool kEnableValidationLayers =
#ifndef NDEBUG
    true;
#else
    false;
#endif

inline constexpr std::array<const char*, 1> kValidationLayers = { "VK_LAYER_KHRONOS_validation" };

inline constexpr std::array<const char*, 1> kDeviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
