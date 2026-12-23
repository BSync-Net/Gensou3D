cmake_minimum_required(VERSION 3.24)

project(Gensou3D
    VERSION 0.1.0
    DESCRIPTION "Anime focused 3D Engine"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(GENSOU3D_ENGINE_NAME "Gensou3D")
set(GENSOU3D_ENGINE_VERSION ${PROJECT_VERSION})
set(GENSOU3D_ENGINE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(GENSOU3D_ENGINE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(GENSOU3D_ENGINE_VERSION_PATCH ${PROJECT_VERSION_PATCH})

set(GENSOU3D_APP_NAME "Gensou Lab")
set(GENSOU3D_APP_VERSION ${PROJECT_VERSION})
set(GENSOU3D_APP_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(GENSOU3D_APP_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(GENSOU3D_APP_VERSION_PATCH ${PROJECT_VERSION_PATCH})

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/templates/BuildConfig.hpp.in"
    "${CMAKE_BINARY_DIR}/generated/Gensou3D/BuildConfig.hpp"
    @ONLY
)

option(GENSOU3D_BUILD_SANDBOX
    "Build the Gensou3D sandbox application"
    ON
)

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake"
)
include(CompilerOptions)

add_subdirectory(backend)

if(GENSOU3D_BUILD_SANDBOX)
    add_subdirectory(sandbox)
endif()

#add_subdirectory(runtime)

#add_subdirectory(frontend)
