#include <VulkanDevice.hpp>

#include <stdexcept>

namespace Gensou3D::Vulkan {

    /**
     * Retrieve a list of available physical devices (GPUs) for a Vulkan instance.
     *
     * Follows Vulkan's standard two-call enumeration pattern: first query the
     * count, allocate storage, then fetch the handles.
     * 
     * See the Khronos Vulkan specification/docs for vkEnumeratePhysicalDevices.
     * (https://docs.vulkan.org/spec/latest/chapters/devsandqueues.html)
     */
    PhysicalDevices getPhysicalDevices(Instance* instance)
    {
        if (instance == nullptr) {
            throw std::invalid_argument(
                "[Gensou3D] Cannot enumerate devices using a null Vulkan instance."
            );
        }

        uint32_t deviceCount = 0;

        VkResult result = vkEnumeratePhysicalDevices(
            instance->instance,
            &deviceCount,
            nullptr
        );

        if (result != VK_SUCCESS) {
            throw std::runtime_error(
                "[Gensou3D] Failed to enumerate physical devices."
            );
        }

        if (deviceCount == 0) {
            throw std::runtime_error(
                "[Gensou3D] No compatible physical devices found."
            );
        }

        PhysicalDevices devices(deviceCount);

        result = vkEnumeratePhysicalDevices(
            instance->instance,
            &deviceCount,
            devices.data()
        );

        if (result != VK_SUCCESS) {
            throw std::runtime_error(
                "[Gensou3D] Failed to retrieve physical devices."
            );
        }

        return devices;
    }

    /**
     * Retrieve the properties of a physical device using VkPhysicalDeviceProperties2.
     *
     * Note: `sType` must be set explicitly in Vulkan before passing a struct to
     * a Vulkan function.
     * 
     * See vkGetPhysicalDeviceProperties2 in the Vulkan docs.
     * (https://docs.vulkan.org/refpages/latest/refpages/source/VkPhysicalDeviceProperties2.html)
     */
    PhysicalDeviceProperties getPhysicalDeviceProperties(
        VkPhysicalDevice device
    ) {
        if (device == VK_NULL_HANDLE) {
            throw std::invalid_argument(
                "[Gensou3D] Cannot query properties of a null physical device."
            );
        }

        PhysicalDeviceProperties properties{};

        properties.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;

        vkGetPhysicalDeviceProperties2(
            device,
            &properties
        );

        return properties;
    }
}