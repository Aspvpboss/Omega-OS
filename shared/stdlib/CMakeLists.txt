# Create an INTERFACE library so any target linking to it inherits the sources and headers
add_library(shared_stdlib INTERFACE)

# Add your C and ARM assembly source files
target_sources(shared_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/src/arch/${TARGET_ARCH}/syscall.s
    # Add additional .c or .s files here
)

# Expose the include/ directory to any target that links against shared_stdlib
target_include_directories(shared_stdlib INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/include
)
