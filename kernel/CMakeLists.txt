project(omega-kernel C CXX ASM)

# 1. Pure kernel executable (builds standalone omega-kernel.elf without superblock)
add_executable(${PROJECT_NAME}
    main.c
    kernel.c
    block_allocator.c
    systick.c
    syscall.c
    kernel_stdio.c
    elf-loader.c
    arch/${TARGET_ARCH}/systick.S
    arch/${TARGET_ARCH}/syscall.S
    arch/${TARGET_ARCH}/putchar.S
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_set_program_version(${PROJECT_NAME} "0.1")

if(${TARGET_ARCH} STREQUAL "rp2040")

# Enable usb output, disable uart output
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 1)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        pico_stdlib
        hardware_exception
        hardware_irq
        hardware_timer
        hardware_clocks
        hardware_spi
        hardware_i2c
        hardware_dma
        hardware_pio
        hardware_pwm
        hardware_adc
        hardware_flash
        pico_sync
        pico_multicore
        hardware_sync
        omega_stdlib        
)
endif()


target_include_directories(${PROJECT_NAME} 
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)

pico_set_linker_script(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/linker/arch/${TARGET_ARCH}/kernel.ld)

target_compile_options(${PROJECT_NAME} PRIVATE
    -O2
    -g0
)

# Generates standalone omega-kernel.elf, omega-kernel.bin, omega-kernel.uf2
pico_add_extra_outputs(${PROJECT_NAME})

set(KERNEL_API_ELF "${CMAKE_CURRENT_BINARY_DIR}/omega-kernel-api.elf")

add_custom_command(
    OUTPUT "${KERNEL_API_ELF}"
    COMMAND "${CMAKE_OBJCOPY}"
            -L main
            -L end
            -L __end__
            -L __bss_start__
            -L __bss_end__
            -L __data_start__
            -L __data_end__
            -L __etext
            -L __HeapLimit
            -L __StackTop
            -L __StackLimit
            -L __StackBottom
            -L __StackOneTop
            -L __StackOneBottom
            $<TARGET_FILE:${PROJECT_NAME}>
            "${KERNEL_API_ELF}"
    DEPENDS ${PROJECT_NAME}
    COMMENT "Creating omega-kernel-api.elf for user process symbol linking"
    VERBATIM
)

add_custom_target(kernel_api DEPENDS "${KERNEL_API_ELF}")


# this combines kernel & superblock into one uf2 file, it is black magic
set(SUPERBLOCK_BIN "${CMAKE_BINARY_DIR}/superblock/superblock.bin")
set(SUPERBLOCK_UF2 "${CMAKE_CURRENT_BINARY_DIR}/superblock.uf2")
set(COMBINED_UF2   "${CMAKE_CURRENT_BINARY_DIR}/omega-os.uf2")

add_custom_command(
    OUTPUT "${COMBINED_UF2}"
    COMMAND picotool uf2 convert "${SUPERBLOCK_BIN}" -t bin -o 0x10020000 "${SUPERBLOCK_UF2}"
    COMMAND ${CMAKE_COMMAND} -E cat
            "${CMAKE_CURRENT_BINARY_DIR}/omega-kernel.uf2"
            "${SUPERBLOCK_UF2}"
            > "${COMBINED_UF2}"
    DEPENDS ${PROJECT_NAME} superblock_bin "${SUPERBLOCK_BIN}"
    COMMENT "Combining omega-kernel.uf2 and superblock.bin into omega-os.uf2"
    VERBATIM
)

add_custom_target(omega_os ALL DEPENDS "${COMBINED_UF2}")
