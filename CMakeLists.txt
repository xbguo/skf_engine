cmake_minimum_required(VERSION 3.10)
project(skf_utility VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ========== 全局编译选项 ==========
if(CMAKE_C_COMPILER_ID MATCHES "MSVC")
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# 默认构建类型
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# ========== 模块开关 ==========
option(BUILD_SKF_WRAPPER "Build SKF standard interface wrapper"        ON)
option(BUILD_SKF_BROWSER "Build UKey browser (CLI tool)"                ON)
option(BUILD_SKF_ENGINE  "Build OpenSSL Engine"                          OFF)
option(BUILD_SKF_CARD    "Build virtual smart card (software impl)"      OFF)

# ========== 公共头文件路径 ==========
include_directories(${CMAKE_SOURCE_DIR}/include)

# ========== 按需构建 ==========
if(BUILD_SKF_WRAPPER)
    add_subdirectory(skf_wrapper)
endif()

if(BUILD_SKF_BROWSER)
    add_subdirectory(skf_browser)
endif()

if(BUILD_SKF_ENGINE)
    find_package(OpenSSL REQUIRED)
    add_subdirectory(skf_engine)
endif()

if(BUILD_SKF_CARD)
    add_subdirectory(skf_card)
endif()