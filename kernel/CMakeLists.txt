project(omega-kernel C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
# This is where you add new source files
add_executable(${PROJECT_NAME}
    main.c
    kernel.c
    block_allocator.c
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
    -O2
    -g0
)

target_link_options(${PROJECT_NAME} PRIVATE
    -Wl,-s
    -Wl,--gc-sections
)
