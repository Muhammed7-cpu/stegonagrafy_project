cmake_minimum_required(VERSION 3.20)

project(stego LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------
# Библиотека со стеганографией
# -----------------------------

add_library(stego_lib
    src/stego.cpp
)

target_include_directories(stego_lib
    PUBLIC
        include
)

# -----------------------------
# Основная программа
# -----------------------------

add_executable(stego
    src/main.cpp
)

target_link_libraries(stego
    PRIVATE
        stego_lib
)

# -----------------------------
# Тесты
# -----------------------------

enable_testing()

add_executable(stego_tests
    tests/test_stego.cpp
)

target_link_libraries(stego_tests
    PRIVATE
        stego_lib
)

add_test(
    NAME stego_tests
    COMMAND stego_tests
)