cmake_minimum_required(VERSION 3.25)

project("Distribution"
        VERSION "0.0.0"
        LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 26)

if(NOT CMAKE_BUILD_TYPE)
 set(CMAKE_BUILD_TYPE "Debug")
endif()

include(cmake/Sources.cmake)
add_executable(distribution ${sources})
target_include_directories(distribution PRIVATE include/)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
 add_compile_options(-Werror -Wall -fsanitize=address -O0 -g)
else()
 add_compile_options(-O3 -ffast-math)
endif()
