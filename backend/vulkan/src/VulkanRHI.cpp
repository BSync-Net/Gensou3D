#include <gensou/rhi/RHI.hpp>

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <vulkan/vulkan.h>

#include <VulkanInstance.hpp>
#include <VulkanDevice.hpp>

// Vulkan Backend Implementation GPU
class VulkanGPU : public Gensou3D::rhi::GPU {
	protected:
		VkPhysicalDevice handle;
	public:
		
		VulkanGPU(VkPhysicalDevice device, Info deviceInfo)
			: handle(device) {
			this->info = std::move(deviceInfo);
		}
};

//Store RHI state data
struct Gensou3D::RHI::State {
	Gensou3D::Vulkan::Instance instance;
	std::vector<std::unique_ptr<Gensou3D::rhi::GPU>> availableGPUs;
};

namespace {
	/**
	 * Compile info from VkPhysicalDeviceProperties2 into GPUinfo.
	 */
	Gensou3D::rhi::GPU::Info compileDeviceInfo(VkPhysicalDevice device) {
		Gensou3D::rhi::GPU::Info info{};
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

	// Avoid allocation issues
	pState->availableGPUs.clear();
	pState->availableGPUs.reserve(devices.size());

	for (const auto& device : devices) {

		Gensou3D::rhi::GPU::Info info = compileDeviceInfo(device);
		gpuList.push_back(info.deviceName);

		auto gpu = std::make_unique<VulkanGPU> (
			device,
			info
		);

		pState->availableGPUs.push_back(std::move(gpu));
	}
}



/**
 * Find and retrive a GPU (handle + info) from Gensou3D::RHI::availableGPUs by name.
 * Returns the first matching GPU using substring search, or nullptr if none match.
 */

const Gensou3D::rhi::GPU* Gensou3D::RHI::getGPU(std::string_view name) const {
	for (const auto& gpu : pState->availableGPUs) {
		Gensou3D::rhi::GPU::Info info = gpu->getInfo();
		if (info.deviceName.find(name) != std::string_view::npos) {
			return gpu.get();
		}
	}
	return nullptr;
}

// Provide read-only access to the GPU info
const Gensou3D::rhi::GPU::Info& Gensou3D::RHI::getGPUInfo(const Gensou3D::rhi::GPU* gpu) const {
	return gpu->getInfo();
}

