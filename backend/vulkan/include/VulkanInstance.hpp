#pragma once

#include <vulkan/vulkan.h>

namespace Gensou3D::Vulkan {

    struct Instance
    {
        VkInstance instance;
        VkDebugUtilsMessengerEXT debugMessenger;
        bool enableValidation;
    };
    
    Gensou3D::Vulkan::Instance createInstance(bool enableValidation);
    void destroyInstance(Instance& Instance);
}