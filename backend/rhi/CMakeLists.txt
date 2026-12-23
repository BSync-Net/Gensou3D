add_library(Gensou3D_RHI STATIC)
add_library(Gensou3D::RHI ALIAS Gensou3D_RHI)

target_sources(Gensou3D_RHI
    PRIVATE
        src/RHI.cpp
)

target_include_directories(Gensou3D_RHI
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Gensou3D_RHI
    PRIVATE
        Gensou3D::Vulkan
        Vulkan::Vulkan
)
