project(omega-spi-driver C CXX ASM)

add_executable(${PROJECT_NAME}
    main.c
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_set_program_version(${PROJECT_NAME} "0.1")

# Disable USB/UART stdio on user processes so it doesn't bloat the binary or fight the kernel for USB
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_enable_stdio_usb(${PROJECT_NAME} 0)

target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_gpio
    hardware_spi
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)

# Enable PIC, optimize for size, and disable debug symbols (-g0)
target_compile_options(${PROJECT_NAME} PRIVATE
    -fPIC
    -Os
    -g0
)

# Strip symbol table & debug sections (-s) and discard unused functions
target_link_options(${PROJECT_NAME} PRIVATE
    -Wl,-s
    -Wl,--gc-sections
)

