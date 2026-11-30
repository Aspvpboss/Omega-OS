project(omega-kernel C CXX ASM)

# 1. Pure kernel executable (builds standalone omega-kernel.elf without superblock)
add_executable(${PROJECT_NAME}
    main.c
    kernel.c
    block_allocator.c
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_set_program_version(${PROJECT_NAME} "0.1")

pico_enable_stdio_uart(${PROJECT_NAME} 1)
pico_enable_stdio_usb(${PROJECT_NAME} 1)

target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_exception
    hardware_irq
    hardware_timer
    hardware_clocks
    pico_sync
    pico_multicore
    hardware_sync
)

target_include_directories(${PROJECT_NAME} 
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)

pico_set_linker_script(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/linker/kernel.ld)

target_compile_options(${PROJECT_NAME} PRIVATE
    -O2
    -g0
)

# Generates standalone omega-kernel.elf, omega-kernel.bin, omega-kernel.uf2
pico_add_extra_outputs(${PROJECT_NAME})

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
    DEPENDS ${PROJECT_NAME} "${SUPERBLOCK_BIN}"
    COMMENT "Combining omega-kernel.uf2 and superblock.bin into omega-os.uf2"
    VERBATIM
)

add_custom_target(omega_os ALL DEPENDS "${COMBINED_UF2}")
