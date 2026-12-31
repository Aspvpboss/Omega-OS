add_library(omega_stdlib INTERFACE)

target_sources(omega_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/src/arch/${TARGET_ARCH}/syscall.S
    ${CMAKE_CURRENT_LIST_DIR}/src/omeg_stdio.c
    ${CMAKE_CURRENT_LIST_DIR}/src/omeg_stdlib.c
)

target_include_directories(omega_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/include
)
