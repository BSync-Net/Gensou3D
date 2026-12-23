#include <dev/VulkanValidation.hpp>

#include <iostream>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

#include <vulkan/vulkan.h>

// Standard Khronos validation layer name used during development.
// See: https://github.com/KhronosGroup/Vulkan-ValidationLayers
// or LunarG Vulkan SDK: https://vulkan.lunarg.com

std::vector<const char*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

/**
 * Print Vulkan validation/debug messages to `std::cerr` with a severity tag.
 *
 * Returning VK_FALSE tells Vulkan not to abort the call that triggered the message.
 */

VKAPI_ATTR VkBool32 VKAPI_CALL Gensou3D::Vulkan::Dev::debugCallback
(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    void* pUserData
)
{
    (void)messageType;
    (void)pUserData;

    const char* severity = "UNKNOWN";

    switch (messageSeverity) {
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
            severity = "VERBOSE";
            break;

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            severity = "INFO";
            break;

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
            severity = "WARNING";
            break;

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            severity = "ERROR";
            break;
    }

    std::cerr << "[VULKAN " << severity << "] "
                << pCallbackData->pMessage << '\n';

    return VK_FALSE;
}

/**
 * Check whether all layers in `validationLayers` are available on the system.
 */

bool Gensou3D::Vulkan::Dev::hasValidationLayer() {
    uint32_t layerCount = 0;

    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(
        &layerCount,
        availableLayers.data()
    );

    for (const char* layerName : validationLayers) {

        bool found = false;

        for (const auto& layerProps : availableLayers) {
            if (
                strcmp(layerName, layerProps.layerName) == 0
            ) {
                found = true;
                break;
            }
        }

        if (!found) return false;
    }
    return true;
}

/**
 * Enable `validationLayers` on `createInfo` if available.
 * Return false if any required validation layer is not installed.
 */

bool Gensou3D::Vulkan::Dev::addValidation(VkInstanceCreateInfo* createInfo) {
    if (!Gensou3D::Vulkan::Dev::hasValidationLayer()) return false;

    createInfo->enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
    createInfo->ppEnabledLayerNames = validationLayers.data();

    return true;
}