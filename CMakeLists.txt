cmake_minimum_required(VERSION 3.28)
project(SorcererShowdownRemake VERSION 0.001 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Files/Source")
set(HEADER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Files/Header")

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${SOURCE_DIR}/*.cpp")

add_executable(SorcererShowdownRemake ${SOURCES})
target_include_directories(SorcererShowdownRemake PRIVATE "${HEADER_DIR}")

if(MSVC)
    target_compile_options(SorcererShowdownRemake PRIVATE 
        /EHsc /utf-8 /W4 /permissive-
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(SorcererShowdownRemake PRIVATE
        -Wall -Wextra -Wpedantic -Wshadow -Wno-unused-parameter -Wno-missing-field-initializers
    )
endif()