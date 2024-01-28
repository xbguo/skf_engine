cmake_minimum_required(VERSION 3.10)

project(skf_engine VERSION 1.0)
if (CMAKE_C_COMPILER_ID MATCHES "MSVC")
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

add_library(skf_engine SHARED skf.c skf_loader.c)

add_subdirectory(check)