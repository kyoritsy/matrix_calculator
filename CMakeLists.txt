cmake_minimum_required(VERSION 3.16)

project(matrix_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(matrix_lib
    src/matrix.cpp
)

target_include_directories(matrix_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(matrix_app
    src/main.cpp
)

target_link_libraries(matrix_app PRIVATE matrix_lib)

enable_testing()
add_subdirectory(tests)