add_library(Gensou3D_Vulkan STATIC)
add_library(Gensou3D::Vulkan ALIAS Gensou3D_Vulkan)

target_sources(Gensou3D_Vulkan
    PRIVATE
        
        src/VulkanDevice.cpp
        src/dev/VulkanValidation.cpp
        src/dev/DebugMessage.cpp
        src/VulkanRHI.cpp
 "src/VulkanInstance.cpp")

target_include_directories(Gensou3D_Vulkan
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/generated>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Gensou3D_Vulkan
    PUBLIC
        Vulkan::Vulkan
        Gensou3D::RHI
    PRIVATE
        SDL3::SDL3
)

gensou3d_configure_target(Gensou3D_Vulkan)
