#include <gensou/rhi/RHI.hpp>

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <vulkan/vulkan.h>

#include <VulkanInstance.hpp>
#include <VulkanDevice.hpp>

//Vulkan implemtation of GPU structure
struct Gensou3D::RHI::GPU {
	VkPhysicalDevice handle;
	Gensou3D::RHI::GPUInfo info;
};

//Store RHI state data
struct Gensou3D::RHI::State {
	Gensou3D::Vulkan::Instance instance;
	std::vector<Gensou3D::RHI::GPU> availableGPUs;
};

namespace {
	/**
	 * Compile info from VkPhysicalDeviceProperties2 into GPUinfo.
	 */
	Gensou3D::RHI::GPUInfo compileDeviceInfo(VkPhysicalDevice device) {
		Gensou3D::RHI::GPUInfo info{};
		auto properties = Gensou3D::Vulkan::getPhysicalDeviceProperties(device);

		info.deviceName = properties.properties.deviceName;
		info.deviceID = properties.properties.deviceID;
		info.vendorID = properties.properties.vendorID;

		return info;
	}
}

Gensou3D::RHI::RHI() : pState(std::make_unique<State>()) {}
Gensou3D::RHI::~RHI() = default;

/**
 * Initialize the RHI and Vulkan backend
 *  - Create the vulkan instance.
 *  - Setup validation layers and debug messenger (if enabled)
 *  - Find and store compatible GPU (handle and info)
 * 
 * @param {bool} devMode - enable developer features (e.g validation and debugging)
 */

void Gensou3D::RHI::init(bool devMode) {
	Gensou3D::Vulkan::Instance instance = Gensou3D::Vulkan::createInstance(devMode);
	pState->instance = instance;

	auto devices = Gensou3D::Vulkan::getPhysicalDevices(&instance);
	pState->availableGPUs.clear();

	for (const auto& device : devices) {
		GPU gpu{};
		gpu.handle = device;
		gpu.info = compileDeviceInfo(device);

		pState->availableGPUs.push_back(std::move(gpu));
	}
}

/**
 * Find and retrive a GPU (handle + info) from Gensou3D::RHI::availableGPUs by name.
 * Returns the first matching GPU using substring search, or nullptr if none match.
 */

const Gensou3D::RHI::GPU* Gensou3D::RHI::getGPU(std::string_view name) const {
	for (const auto& gpu : pState->availableGPUs) {
		if (gpu.info.deviceName.find(name) != std::string_view::npos) {
			return &gpu;
		}
	}
	return nullptr;
}

/**
 * Retrive the device info from the given GPU.
 * Throws std::invalid_argument if `gpu` is null.
 */

const Gensou3D::RHI::GPUInfo& Gensou3D::RHI::getGPUInfo(const GPU* gpu) const {
	if (!gpu) {
		throw std::invalid_argument("Null GPU pointer passed to getGPUInfo.");
	}
	return gpu->info;
}
