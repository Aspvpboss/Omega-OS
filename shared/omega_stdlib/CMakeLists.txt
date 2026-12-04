add_library(omega_stdlib INTERFACE)

target_sources(omega_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/src/arch/${TARGET_ARCH}/syscall.s
)

target_include_directories(omega_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/include
)
