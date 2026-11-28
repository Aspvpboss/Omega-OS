project(omega-kernel C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
# This is where you add new source files
add_executable(${PROJECT_NAME}
    main.c
    kernel.c
    block_allocator.c
    superblock_embed.S
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_set_program_version(${PROJECT_NAME} "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(${PROJECT_NAME} 1)
pico_enable_stdio_usb(${PROJECT_NAME} 1)

# Add any pico libraries you use here to link them
target_link_libraries(${PROJECT_NAME}
    # Core runtime & standard I/O
    pico_stdlib

    # Kernel scheduling, syscalls & interrupts
    hardware_exception
    hardware_irq
    hardware_timer
    hardware_clocks

    # Synchronization & SMP (dual-core)
    pico_sync
    pico_multicore
    hardware_sync
)

# Add the standard include files to the build
target_include_directories(${PROJECT_NAME} 
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)
pico_set_linker_script(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/linker/kernel.ld)

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C,CXX>:-O2 -g0>
    $<$<COMPILE_LANGUAGE:ASM>:-I${CMAKE_CURRENT_BINARY_DIR}>
)


# superblock packing
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(SUPERBLOCK_BIN "${CMAKE_CURRENT_BINARY_DIR}/superblock.bin")
set(PACK_SCRIPT "${CMAKE_SOURCE_DIR}/tools/superblock_packer.py") 

add_custom_command(
    OUTPUT "${SUPERBLOCK_BIN}"
    COMMAND ${Python3_EXECUTABLE} "${PACK_SCRIPT}"
            "${SUPERBLOCK_BIN}"
            "$<TARGET_FILE:omega_init>"
            "$<TARGET_FILE:omega_sdcard_driver>"
            "$<TARGET_FILE:omega_spi_driver>"
    DEPENDS omega_init omega_sdcard_driver omega_spi_driver "${PACK_SCRIPT}"
    COMMENT "Packing superblock.bin"
    VERBATIM
)

add_custom_target(generate_superblock DEPENDS "${SUPERBLOCK_BIN}")
add_dependencies(${PROJECT_NAME} generate_superblock)

set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/superblock_embed.S"
    PROPERTIES OBJECT_DEPENDS "${SUPERBLOCK_BIN}"
)

pico_add_extra_outputs(${PROJECT_NAME})
