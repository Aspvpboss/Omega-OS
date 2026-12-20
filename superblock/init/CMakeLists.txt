project(init C CXX ASM)

set(USER_SOURCES
    main.c
)

add_executable(${PROJECT_NAME}
    ${USER_SOURCES}
)


configure_omega_user_process(${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} PRIVATE
    omega_driver_sdk
    omega_user_sdk
    omega_stdlib
)
