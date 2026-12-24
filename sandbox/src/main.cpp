#include <iostream>
#include <string>

#include <gensou/rhi/RHI.hpp>

int main() {
	std::cout << "Welcome to Gensou3D Sandbox!" << std::endl;
	std::cout << "Gensou3D engine is running." << std::endl;
	std::cout << "Available GPUs: " << std::endl;

	Gensou3D::RHI rhi;

	rhi.init(false);

	for (const std::string& gpuName : rhi.gpuList) {
		const Gensou3D::rhi::GPU* gpu = rhi.getGPU(gpuName);
		if (gpu) {
			const auto& info = rhi.getGPUInfo(gpu);
			std::cout << "\n";
			std::cout << "GPU: " << info.deviceName << std::endl
				<< "---------------------------------------------------------" << std::endl
				<< "Device ID: " << info.deviceID << std::endl
				<< "Vendor ID: " << info.vendorID << std::endl;
		}
		else {
			std::cout << "Requested GPU not found.\n";
		}                         
	}

	return 0;
}
