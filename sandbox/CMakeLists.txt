add_executable(Gensou3D_Sandbox)

target_sources(Gensou3D_Sandbox
    PRIVATE
        src/main.cpp
)

target_link_libraries(Gensou3D_Sandbox
    PRIVATE
        Gensou3D::RHI
)

gensou3d_configure_target(Gensou3D_Sandbox)
