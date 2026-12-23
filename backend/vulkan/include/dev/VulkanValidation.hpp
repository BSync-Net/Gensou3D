#pragma once

#include <vulkan/vulkan.h>

namespace Gensou3D::Vulkan::Dev {
    VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback
    (
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData
    );
    
    bool hasValidationLayer();
    bool addValidation(VkInstanceCreateInfo* createInfo);
}