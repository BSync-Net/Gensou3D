#pragma once

#include <vector>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include <gensou/rhi/Device.hpp>

namespace Gensou3D {
	class RHI {
	public:

		std::vector<std::string> gpuList;

		RHI();
		~RHI();

		void init(bool devMode);
		const rhi::GPU* getGPU(std::string_view name) const;
		const rhi::GPU::Info& getGPUInfo(const rhi::GPU* gpu) const;

	private:
		struct State;
		std::unique_ptr<State> pState;
	};
}
