#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIInstanceVulkan)

using namespace RHI;

inline constexpr bool kEnableValidationLayers =
#ifndef NDEBUG
true;
#else
false;
#endif

inline constexpr std::array<const char*, 1> kValidationLayers = { "VK_LAYER_KHRONOS_validation" };


RHI::InstanceVulkan::InstanceVulkan(void* _window)
{
    if (kEnableValidationLayers && !CheckValidationLayerSupport())
    {
        LOG(logFatal, LogRHIInstanceVulkan, "validation layers requested, but not available!");
    }
    LOG(logTemp, LogRHIInstanceVulkan, "Creating Vulkan Instance...");
    VkApplicationInfo appInfo{};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = "Neko Engine";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName        = "Neko Engine";
    appInfo.engineVersion      = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_3;

    VkValidationFeatureEnableEXT enables[] = { VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT, VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT };

    VkValidationFeaturesEXT features{};
    features.sType                         = VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT;
    features.enabledValidationFeatureCount = 2;
    features.pEnabledValidationFeatures    = enables;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType            = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pNext            = &features;
    createInfo.pApplicationInfo = &appInfo;

    std::vector<const char*> extensions = GetRequiredExtensions(_window);
    createInfo.enabledExtensionCount    = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames  = extensions.data();

    VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
    if (kEnableValidationLayers)
    {
        createInfo.enabledLayerCount   = static_cast<uint32_t>(kValidationLayers.size());
        createInfo.ppEnabledLayerNames = kValidationLayers.data();

        PopulateDebugMessengerCreateInfo(debugCreateInfo);
        createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
    }
    else
    {
        createInfo.enabledLayerCount = 0;

        createInfo.pNext = nullptr;
    }

    if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIInstanceVulkan,"failed to create instance!");
    }
    volkLoadInstance(instance); // Load instance function from volk to destroy later

    if (kEnableValidationLayers)
        SetupDebugMessenger(instance); // Enable debug messenger after creating instance
}

RHI::InstanceVulkan::~InstanceVulkan()
{
    LOG(logInfo, LogRHIInstanceVulkan, "Instance destroy");
    if (kEnableValidationLayers)
        DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
    vkDestroyInstance(instance, nullptr);
}

void InstanceVulkan::SetupDebugMessenger(VkInstance_T* instance)
{
    if (!kEnableValidationLayers)
        return;

    VkDebugUtilsMessengerCreateInfoEXT createInfo;
    PopulateDebugMessengerCreateInfo(createInfo);

    if (CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIInstanceVulkan, "failed to set up debug messenger!");
    }
}

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType,
                                                    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData)
{
    const char* type = "Unknown";
    if (messageType & VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT)
        type = "General";
    if (messageType & VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT)
        type = "Validation";
    if (messageType & VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT)
        type = "Performance";

    const char* msg   = pCallbackData->pMessage;
    const char* msgId = pCallbackData->pMessageIdName ? pCallbackData->pMessageIdName : "Unknown";

    // if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT) LOG(logTemp, LogVulkanDebug, "[", type, "][", msgId, "] ", msg);
    if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
        LOG(logInfo, LogRHIInstanceVulkan, "[", type, "][", msgId, "] ", msg);
    if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        LOG(logWarning, LogRHIInstanceVulkan, "[", type, "][", msgId, "] ", msg);
    if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
        LOG(logError, LogRHIInstanceVulkan, "[", type, "][", msgId, "] ", msg);

    return VK_FALSE;
}

VkResult InstanceVulkan::CreateDebugUtilsMessengerEXT(VkInstance_T* instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator,
                                                      VkDebugUtilsMessengerEXT_T** pDebugMessenger)
{
    auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    if (func != nullptr)
    {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    }
    return VK_ERROR_EXTENSION_NOT_PRESENT;
}

void InstanceVulkan::DestroyDebugUtilsMessengerEXT(VkInstance_T* instance, VkDebugUtilsMessengerEXT_T* debugMessenger, const VkAllocationCallbacks* pAllocator)
{
    auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    if (func != nullptr)
    {
        func(instance, debugMessenger, pAllocator);
    }
}

void InstanceVulkan::PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo)
{
    createInfo                 = {};
    createInfo.sType           = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    createInfo.messageType     = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    createInfo.pfnUserCallback = DebugCallback;
}

bool InstanceVulkan::CheckValidationLayerSupport()
{
    uint32_t layerCount = 0;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

    for (const char* layerName : kValidationLayers)
    {
        bool layerFound = false;

        for (const auto& layerProperties : availableLayers)
        {
            if (strcmp(layerName, layerProperties.layerName) == 0)
            {
                layerFound = true;
                break;
            }
        }

        if (!layerFound)
        {
            return false;
        }
    }

    return true;
}

std::vector<const char*> InstanceVulkan::GetRequiredExtensions(void* _window)
{
    SDL_Window* window = static_cast<SDL_Window*>(_window);

    if (!window)
    {
        LOG(logError, LogRHIInstanceVulkan, "Invalid SDL Window provided for Vulkan instance creation.");
        return {};
    }

    unsigned int extensionCount = 0;

    if (!SDL_Vulkan_GetInstanceExtensions(window, &extensionCount, nullptr))
    {
        LOG(logError, LogRHIInstanceVulkan, "SDL_Vulkan_GetInstanceExtensions failed.");
        return {};
    }

    std::vector<const char*> extensions(extensionCount);

    if (!SDL_Vulkan_GetInstanceExtensions(window, &extensionCount, extensions.data()))
    {
        LOG(logError, LogRHIInstanceVulkan, "SDL_Vulkan_GetInstanceExtensions failed.");
        return {};
    }

#if defined(_DEBUG)
    if (kEnableValidationLayers)
    {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }
#endif

    return extensions;
}
