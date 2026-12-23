# cmake/CompilerOptions.cmake
function(gensou3d_configure_target target)
    if(MSVC)
        target_compile_options(${target}
            PRIVATE
                /W4
                /permissive-
                /utf-8
        )
    else()
        target_compile_options(${target}
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )
    endif()
endfunction()