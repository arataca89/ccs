cmake_minimum_required(VERSION 3.16)

project(ccs_hash_table LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(ht
    src/main.c
    src/hash_table.c
)

target_include_directories(ht PRIVATE include)