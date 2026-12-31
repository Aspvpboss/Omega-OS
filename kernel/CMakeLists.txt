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
    process.c
    scheduler.c
    arch/${TARGET_ARCH}/systick.S
    arch/${TARGET_ARCH}/syscall.S
    arch/${TARGET_ARCH}/stdio.S
    arch/${TARGET_ARCH}/context_switch.c
    arch/${TARGET_ARCH}/interupts.S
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
        pico_multicore
        omega_stdlib        
)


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
endif()


add_custom_target(omega_os ALL DEPENDS "${COMBINED_UF2}")
