cmake_minimum_required(VERSION 3.16)
project(CV)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON )

add_compile_options(-O2)
find_package(OpenMP)
add_compile_options(-fopenmp)
if (OpenMP_CXX_FOUND)
    message(STATUS "Looking for OpenMP - found")
else()
    message(STATUS "Looking for OpenMP - not found")
endif()

add_subdirectory(third_party/stb)
add_subdirectory(libs/base)
add_subdirectory(libs/images)

add_subdirectory(src)