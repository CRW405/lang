cmake_minimum_required(VERSION 3.16)
project(basics C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(lang main.c)

target_include_directories(lang PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_options(lang PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Werror
)

add_custom_target(check
    DEPENDS lang
)
