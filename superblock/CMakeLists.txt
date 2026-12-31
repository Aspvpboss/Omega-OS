# Base SDK for all user processes (syscalls & shared headers)
add_library(omega_user_sdk INTERFACE)
target_include_directories(omega_user_sdk INTERFACE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/shared
)

# Driver SDK: adds Pico SDK hardware headers & compile definitions (static inline register/MMIO helpers)
# without linking non-PIC SDK runtime objects.
add_library(omega_driver_sdk INTERFACE)
target_link_libraries(omega_driver_sdk INTERFACE omega_user_sdk)
target_include_directories(omega_driver_sdk INTERFACE
    $<TARGET_PROPERTY:pico_stdlib,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_gpio_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_spi_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_i2c_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_dma_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_pio_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_pwm_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_adc_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_flash_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:hardware_exception_headers,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:pico_multicore_headers,INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(omega_driver_sdk INTERFACE
    $<TARGET_PROPERTY:pico_stdlib,INTERFACE_COMPILE_DEFINITIONS>
)

function(configure_omega_user_process TARGET_NAME)
    target_link_libraries(${TARGET_NAME} PRIVATE
        omega_user_sdk
        gcc
    )

    target_compile_options(${TARGET_NAME} PRIVATE
        -Os
        -g0
        $<$<COMPILE_LANGUAGE:C,CXX>:-fPIC>
        $<$<COMPILE_LANGUAGE:C,CXX>:-mlong-calls>
        -ffunction-sections
        -fdata-sections
    )

    target_link_options(${TARGET_NAME} PRIVATE
        -pie
        -nostartfiles
        -nodefaultlibs
        -Wl,--no-dynamic-linker
        -Wl,--build-id=none
        -Wl,-z,max-page-size=4096
        -Wl,--no-warn-rwx-segments
        -Wl,-s
        -Wl,--gc-sections
        -Wl,-T,${CMAKE_SOURCE_DIR}/linker/user.ld
    )

    set_target_properties(${TARGET_NAME} PROPERTIES
        LINK_DEPENDS "${CMAKE_SOURCE_DIR}/linker/user.ld"
    )
endfunction()



add_subdirectory(init)
add_subdirectory(sdcard-driver)
add_subdirectory(spi-driver)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(SUPERBLOCK_TARGETS
    init
    sdcard_driver
    spi_driver
)

set(SUPERBLOCK_BIN "${CMAKE_CURRENT_BINARY_DIR}/superblock.bin")

add_custom_command(
    OUTPUT "${SUPERBLOCK_BIN}"
    COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_SOURCE_DIR}/tools/superblock_packer.py"
            "${SUPERBLOCK_BIN}"
            $<TARGET_FILE:init>
            $<TARGET_FILE:sdcard_driver>
            $<TARGET_FILE:spi_driver>
    DEPENDS ${SUPERBLOCK_TARGETS}
            "${CMAKE_SOURCE_DIR}/tools/superblock_packer.py"
    COMMENT "Packing superblock ELF executables into superblock.bin"
    VERBATIM
)

add_custom_target(superblock_bin ALL DEPENDS "${SUPERBLOCK_BIN}")
