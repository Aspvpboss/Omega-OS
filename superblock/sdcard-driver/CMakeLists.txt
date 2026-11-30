project(omega_sdcard_driver C CXX ASM)

set(USER_SOURCES
    main.c
)

add_executable(${PROJECT_NAME}
    ${USER_SOURCES}
)

configure_omega_user_process(${PROJECT_NAME})
