#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace Gensou3D {
	class RHI {
	public:
		struct GPU; //Opaque handle implemented by the active backend

		//Store basic information of a GPU
		struct GPUInfo {
			std::string deviceName;
			uint32_t deviceID;
			uint32_t vendorID;
		};

		RHI();
		~RHI();

		void init(bool devMode);
		const GPU* getGPU(std::string_view name) const;
		const GPUInfo& getGPUInfo(const GPU* gpu) const;

	private:
		struct State;
		std::unique_ptr<State> pState;
	};
}
