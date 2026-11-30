project(omega_spi_driver C CXX ASM)

set(USER_SOURCES
    main.c
)

add_executable(${PROJECT_NAME}
    ${USER_SOURCES}
)

# Apply -fPIC ONLY to your user code, leaving pico_stdlib's internal files untouched
set_source_files_properties(${USER_SOURCES} PROPERTIES
    COMPILE_OPTIONS "-fPIC;-msingle-pic-base;-mpic-register=r9"
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_set_program_version(${PROJECT_NAME} "0.1")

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

pico_set_linker_script(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/linker/user.ld)

# Size optimization and zero debug symbols can safely apply to the whole target
target_compile_options(${PROJECT_NAME} PRIVATE
    -Os
    -g0
)

target_link_options(${PROJECT_NAME} PRIVATE
    -pie
    -Wl,--no-dynamic-linker
    -Wl,-s
    -Wl,--gc-sections
)
