#include <dev/DebugMessage.hpp>

#include <cstring>
#include <vector>
#include <stdexcept>

#include <vulkan/vulkan.h>

#include <dev/VulkanValidation.hpp>

using DebugCreateInfo = VkDebugUtilsMessengerCreateInfoEXT;

// Instance extensions needed for debug messaging.
const std::vector<const char*> validationExtensions = {
    VK_EXT_DEBUG_UTILS_EXTENSION_NAME
};

/**
 * Create a configuration struct for a Vulkan debug messenger.
 * Listen to all severities (verbose, info, warning, error) and message types
 * (general, validation, performance), routing them to `debugCallback`.
 */
DebugCreateInfo Gensou3D::Vulkan::Dev::makeDebugMessageCreateInfo() {
    DebugCreateInfo debugCreateInfo{};

    debugCreateInfo.sType =
        VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;

    debugCreateInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT;
    
    debugCreateInfo.messageType =
        VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;

    debugCreateInfo.pfnUserCallback = Gensou3D::Vulkan::Dev::debugCallback;
    debugCreateInfo.pUserData = nullptr;

    return debugCreateInfo;
}

/**
 * Check whether every extension in `validationExtensions` is supported by
 * the Vulkan loader/driver.
 */ 

bool Gensou3D::Vulkan::Dev::hasDebugMessageExtension() {
    uint32_t extCount = 0;

    // First call gets the number of available instance extensions.
    vkEnumerateInstanceExtensionProperties(
        nullptr,
        &extCount,
        nullptr
    );

    std::vector<VkExtensionProperties> availableExtensions(extCount);

    // Second call populates the list of available extensions.
    vkEnumerateInstanceExtensionProperties(
        nullptr,
        &extCount,
        availableExtensions.data()
    );

    for (const char* extName : validationExtensions) {
        bool found = false;

        for (const auto& EXT : availableExtensions) {

            if (
                strcmp(extName, EXT.extensionName) == 0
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
 * Add `validationExtensions` to `createInfo` if supported.
 * Return false if any required extension is missing.
 */

bool Gensou3D::Vulkan::Dev::addDebugMessageExtension(VkInstanceCreateInfo* createInfo) {

    if (!hasDebugMessageExtension()) return false;

    createInfo->enabledExtensionCount =
        static_cast<uint32_t>(validationExtensions.size());
    
    createInfo->ppEnabledExtensionNames =
        validationExtensions.data();

    return true;
}

/**
 * Load and call `vkCreateDebugUtilsMessengerEXT` to start receiving debug messages.
 *
 * Extension functions are not always exposed directly at compile time, so fetch
 * the function pointer dynamically via `vkGetInstanceProcAddr`.
 * Throw std::runtime_error if loading or creation fails.
 */

void Gensou3D::Vulkan::Dev::createDebugMessenger(
    VkInstance instance,
    VkDebugUtilsMessengerEXT* debugMessenger
) {
    auto createInfo = makeDebugMessageCreateInfo();

    auto func = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
        vkGetInstanceProcAddr(
            instance,
            "vkCreateDebugUtilsMessengerEXT"
        )
    );

    if (!func) {
        throw std::runtime_error(
            "Failed to load vkCreateDebugUtilsMessengerEXT."
        );
    }

    VkResult result = func(
        instance,
        &createInfo,
        nullptr,
        debugMessenger
    );

    if (result != VK_SUCCESS) {
        throw std::runtime_error(
            "Failed to create a Debug Messenger."
        );
    }
}

/**
 * Load and call `vkDestroyDebugUtilsMessengerEXT` if the function is available.
 */

void Gensou3D::Vulkan::Dev::destroyDebugMessenger(
    VkInstance instance,
    VkDebugUtilsMessengerEXT debugMessenger
) {
    auto func = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
        vkGetInstanceProcAddr(
            instance,
            "vkDestroyDebugUtilsMessengerEXT"
        )
    );

    if (func) {
        func(
            instance,
            debugMessenger,
            nullptr
        );
    }
}