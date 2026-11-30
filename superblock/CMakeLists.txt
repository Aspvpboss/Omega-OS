# Header-only interface target for user processes:
# Provides all Pico SDK include paths & definitions, compiles ONLY user sources
# with -fPIC, and resolves all SDK function calls strictly against the kernel's
# exported symbol table (kernel_symbols.ld) with zero SDK objects duplicated in the user ELF.
add_library(omega_user_sdk INTERFACE)
target_include_directories(omega_user_sdk INTERFACE
    ${CMAKE_SOURCE_DIR}
    $<TARGET_PROPERTY:pico_stdlib,INTERFACE_INCLUDE_DIRECTORIES>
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
target_compile_definitions(omega_user_sdk INTERFACE
    $<TARGET_PROPERTY:pico_stdlib,INTERFACE_COMPILE_DEFINITIONS>
)

function(configure_omega_user_process TARGET_NAME)
    add_dependencies(${TARGET_NAME} kernel_api)

    target_link_libraries(${TARGET_NAME} PRIVATE
        omega_user_sdk
    )

    target_compile_options(${TARGET_NAME} PRIVATE
        -Os
        -g0
        $<$<COMPILE_LANGUAGE:C,CXX>:-fPIC>
        $<$<COMPILE_LANGUAGE:C,CXX>:-msingle-pic-base>
        $<$<COMPILE_LANGUAGE:C,CXX>:-mpic-register=r9>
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
        -Wl,--wrap=printf
        -Wl,--wrap=vprintf
        -Wl,--wrap=puts
        -Wl,--wrap=putchar
        -Wl,--wrap=getchar
        -Wl,--wrap=sprintf
        -Wl,--wrap=snprintf
        -Wl,--wrap=vsnprintf
        -Wl,--wrap=malloc
        -Wl,--wrap=calloc
        -Wl,--wrap=realloc
        -Wl,--wrap=free
        -Wl,--wrap=memcpy
        -Wl,--wrap=memset
        -Wl,--wrap=__aeabi_memcpy
        -Wl,--wrap=__aeabi_memset
        -Wl,--wrap=__aeabi_memcpy4
        -Wl,--wrap=__aeabi_memset4
        -Wl,--wrap=__aeabi_memcpy8
        -Wl,--wrap=__aeabi_memset8
        -Wl,--wrap=__aeabi_idiv
        -Wl,--wrap=__aeabi_idivmod
        -Wl,--wrap=__aeabi_ldivmod
        -Wl,--wrap=__aeabi_uidiv
        -Wl,--wrap=__aeabi_uidivmod
        -Wl,--wrap=__aeabi_uldivmod
        -Wl,-T,${CMAKE_SOURCE_DIR}/linker/user.ld
        -Wl,--just-symbols=${CMAKE_BINARY_DIR}/kernel/omega-kernel-api.elf
    )

    set_target_properties(${TARGET_NAME} PROPERTIES
        LINK_DEPENDS "${CMAKE_SOURCE_DIR}/linker/user.ld;${CMAKE_BINARY_DIR}/kernel/omega-kernel-api.elf"
    )
endfunction()

add_subdirectory(init)
add_subdirectory(sdcard-driver)
add_subdirectory(spi-driver)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(SUPERBLOCK_TARGETS
    omega_init
    omega_sdcard_driver
    omega_spi_driver
)

set(SUPERBLOCK_BIN "${CMAKE_CURRENT_BINARY_DIR}/superblock.bin")

add_custom_command(
    OUTPUT "${SUPERBLOCK_BIN}"
    COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_SOURCE_DIR}/tools/superblock_packer.py"
            "${SUPERBLOCK_BIN}"
            $<TARGET_FILE:omega_init>
            $<TARGET_FILE:omega_sdcard_driver>
            $<TARGET_FILE:omega_spi_driver>
    DEPENDS ${SUPERBLOCK_TARGETS}
            "${CMAKE_SOURCE_DIR}/tools/superblock_packer.py"
    COMMENT "Packing superblock ELF executables into superblock.bin"
    VERBATIM
)

add_custom_target(superblock_bin ALL DEPENDS "${SUPERBLOCK_BIN}")

