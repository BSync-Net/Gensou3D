#pragma once

#include <cstdint>
#include <string>

namespace Gensou3D::rhi {

	class GPU {
		public:

			// Required for safe polymorphic destruction
			virtual ~GPU() = default;

			//Store basic information of a GPU
			struct Info {
				std::string deviceName;
				uint32_t deviceID;
				uint32_t vendorID;
			};

			// Provide read-only access to the GPU info
			const Info& getInfo() const { return info; }

		protected:
			Info info{};
	};

}
