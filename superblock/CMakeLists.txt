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

