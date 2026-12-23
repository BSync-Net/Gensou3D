#pragma once

#include <vulkan/vulkan.h>

namespace Gensou3D::Vulkan::Dev {

    using DebugCreateInfo = VkDebugUtilsMessengerCreateInfoEXT;

    DebugCreateInfo makeDebugMessageCreateInfo();

    bool hasDebugMessageExtension();
    bool addDebugMessageExtension(VkInstanceCreateInfo* createInfo);
    void createDebugMessenger(
        VkInstance instance,
        VkDebugUtilsMessengerEXT* debugMessenger
    );

    void destroyDebugMessenger(
        VkInstance instance,
        VkDebugUtilsMessengerEXT debugMessenger
    );

}