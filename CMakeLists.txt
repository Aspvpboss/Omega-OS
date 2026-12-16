cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)

# ====================================================================================
set(TARGET_ARCH "rp2040" CACHE STRING "Target architecture")

if(${TARGET_ARCH} STREQUAL "rp2040")
set(PICO_BOARD pico CACHE STRING "Board type")
include(pico_sdk_import.cmake)
pico_sdk_init()
endif()

# Pull in Raspberry Pi Pico SDK (must be before project)

project(omega-os C CXX ASM)

# Initialise the Raspberry Pi Pico SDK

add_subdirectory(shared)
add_subdirectory(kernel)
add_subdirectory(superblock)
