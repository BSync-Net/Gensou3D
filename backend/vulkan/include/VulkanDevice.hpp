#pragma once

#include <vulkan/vulkan.h>
#include <vector>

#include <VulkanInstance.hpp>

namespace Gensou3D::Vulkan {

    using PhysicalDevices = std::vector<VkPhysicalDevice>;
    using PhysicalDeviceProperties = VkPhysicalDeviceProperties2;

    struct Device {
        VkPhysicalDevice device = VK_NULL_HANDLE;
    };

    PhysicalDevices getPhysicalDevices(
        Instance* instance
    );

    PhysicalDeviceProperties getPhysicalDeviceProperties(
        VkPhysicalDevice device
    );
}