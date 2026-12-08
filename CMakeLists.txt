cmake_minimum_required(VERSION 3.10)
project(Reversi CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(reversi ${SOURCES})
target_include_directories(reversi PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(reversi PRIVATE /W4 /utf-8)
else()
    target_compile_options(reversi PRIVATE -Wall -Wextra)
endif()
