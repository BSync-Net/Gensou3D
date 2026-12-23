#include <iostream>
#include <gensou/rhi/RHI.hpp>

int main() {
	std::cout << "Welcome to Gensou3D Sandbox!\n";
	std::cout << "Gensou3D engine is running.\n";

	Gensou3D::RHI rhi;
	rhi.init(false);

	const Gensou3D::RHI::GPU* gpu = rhi.getGPU("AMD Radeon(TM) 660M");
	if (gpu) {
		const auto& info = rhi.getGPUInfo(gpu);
		std::cout << "Selected GPU: " << info.deviceName << '\n';
	}
	else {
		std::cout << "Requested GPU not found.\n";
	}

	return 0;
}
