
#include <VulkanInstance.hpp>

#include <stdexcept>

#include <vulkan/vulkan.h>

#include <Gensou3D/BuildConfig.hpp>
#include <dev/VulkanValidation.hpp>
#include <dev/DebugMessage.hpp>

/**
 * Create a Vulkan instance with or without a
 * validation layer enabled.
 * 
 * Return a VulkanInstance structure containing:
 *  instance - Vulkan instance handle
 *  debugMessenger - Debug messenger handle
 *  enableValidation - If vulkan validation layers are enabled
 */

Gensou3D::Vulkan::Instance
Gensou3D::Vulkan::createInstance(bool enableValidation) {

    Gensou3D::Vulkan::Instance Instance {
        VK_NULL_HANDLE,
        VK_NULL_HANDLE,
        enableValidation
    };

    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.apiVersion = VK_API_VERSION_1_3;
    appInfo.pNext = nullptr;

    appInfo.pApplicationName = GENSOU3D_APP_NAME;
    appInfo.applicationVersion = VK_MAKE_VERSION(
        GENSOU3D_APP_VERSION_MAJOR,
        GENSOU3D_APP_VERSION_MINOR,
        GENSOU3D_APP_VERSION_PATCH
    );

    appInfo.pEngineName = GENSOU3D_ENGINE_NAME;
    appInfo.engineVersion = VK_MAKE_VERSION(
        GENSOU3D_ENGINE_VERSION_MAJOR,
        GENSOU3D_ENGINE_VERSION_MINOR,
        GENSOU3D_ENGINE_VERSION_PATCH
    );

    auto debugCreateInfo =
        Gensou3D::Vulkan::Dev::makeDebugMessageCreateInfo();

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pNext = nullptr;
    createInfo.pApplicationInfo = &appInfo;

    /**
     * Enable the official Khronos Vulkan Validation Layer if available and enabled.
     * Requires the validation layer to be installed on the device.
     * 
     * Download:
     *      https://github.com/KhronosGroup/Vulkan-ValidationLayers
     * 
     * Alternative:
     *      Install the LunarG Vulkan SDK (https://vulkan.lunarg.com)
     * 
     */
    if (Instance.enableValidation) {

        if (!Gensou3D::Vulkan::Dev::addValidation(&createInfo)) {
            throw std::runtime_error(
                "Could not find any compatible validation layers installed."
            );
        }

        if (!Gensou3D::Vulkan::Dev::addDebugMessageExtension(&createInfo)) {
            throw std::runtime_error(
                "Could not add the debug message extension."
            );
        }

        //Captures validation messages during instance creation and destruction.
        createInfo.pNext = &debugCreateInfo;
    }

    VkResult result = vkCreateInstance(
        &createInfo,
        nullptr,
        &Instance.instance
    );

    if (result != VK_SUCCESS) {
        throw std::runtime_error(
            "Failed to create a Vulkan instance."
        );
    }

    /**
     * Create a Vulkan debugg messenger to recieve validation layer
     * warnings, errors, and diagnostic messages during development,
     * if vulkan validation is available and enabled.
     * 
     * Requires the VK_EXT_debug_utils extension to be enabled.
     */

    if (Instance.enableValidation) {
        try {
            Gensou3D::Vulkan::Dev::createDebugMessenger(
                Instance.instance,
                &Instance.debugMessenger
            );
        }
        catch (...) {
            vkDestroyInstance(Instance.instance, nullptr);

            Instance.instance = VK_NULL_HANDLE;
            Instance.debugMessenger = VK_NULL_HANDLE;

            throw;
        }
    }

    return Instance;
}

/**
 * Destroy a Vulkan instance
 */

void Gensou3D::Vulkan::destroyInstance(
    Gensou3D::Vulkan::Instance& Instance
) {
    if (Instance.instance == VK_NULL_HANDLE) {
        return;
    }

    /**
     * If vulkan validation is enabled, destroy the Debug
     * Messenger before destroying the instance.
     */

    if (
        Instance.enableValidation &&
        Instance.debugMessenger != VK_NULL_HANDLE
    ) {
        Gensou3D::Vulkan::Dev::destroyDebugMessenger(
            Instance.instance,
            Instance.debugMessenger
        );
    }

    vkDestroyInstance(
        Instance.instance,
        nullptr
    );

    Instance.instance = VK_NULL_HANDLE;
    Instance.debugMessenger = VK_NULL_HANDLE;
}
