Gensou3D/
├── frontend/              # Public API
│   ├── include/
│   └── src/
│
├── runtime/               # Gensou Core
│   ├── core/
│   ├── renderer/
│   ├── scene/
│   ├── materials/
│   └── animation/
│
├── backend/               # GPU abstraction and implementations
│   ├── rhi/
│   └── vulkan/            # Kurogane
│
├── editor/                # Gensou Studio application
│   ├── app/
│   ├── viewport/
│   ├── panels/
│   ├── inspectors/
│   └── tools/
│
├── modules/               # Anime rendering and optional features
│   └── anime/
│
├── tools/                 # Standalone developer utilities
│   ├── shader-compiler/
│   └── asset-cooker/
│
├── samples/
├── tests/
├── assets/
└── docs/




backend/
├── rhi/
│   ├── include/
│   │   └── gensou/rhi/
│   │       ├── RHI.hpp
│   │       ├── Device.hpp
│   │       ├── Buffer.hpp
│   │       ├── Image.hpp
│   │       ├── Sampler.hpp
│   │       ├── Shader.hpp
│   │       ├── Pipeline.hpp
│   │       ├── CommandList.hpp
│   │       ├── Synchronization.hpp
│   │       └── Swapchain.hpp
│   └── src/
│
├── vulkan/
│   ├── VulkanBackend.hpp
│   └── src/
│       ├── VulkanDevice.cpp
│       ├── VulkanBuffer.cpp
│       ├── VulkanImage.cpp
│       ├── VulkanPipeline.cpp
│       └── VulkanCommandList.cpp
│
└── null/                   # optional