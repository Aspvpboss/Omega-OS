project(init C CXX ASM)

set(STDLIB_DIR ${CMAKE_SOURCE_DIR}/shared/omega_stdlib/src/arch/${TARGET_ARCH})

set(USER_SOURCES
    main.c
    ${STDLIB_DIR}/syscall.S
)

add_executable(${PROJECT_NAME}
    ${USER_SOURCES}
)


configure_omega_user_process(${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} PRIVATE
    omega_stdlib
)
