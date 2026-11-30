# skf_wrapper: 对各厂商 SKF 动态库的代理封装
# 产出物: skf_wrapper.dll / libskf_wrapper.so
add_library(skf_wrapper SHARED
    skf.c
    skf_loader.c
)
target_include_directories(skf_wrapper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(UNIX)
    target_link_libraries(skf_wrapper PRIVATE dl)
endif()

# 测试程序（test/ 目录）
if(BUILD_SKF_WRAPPER AND EXISTS "${CMAKE_SOURCE_DIR}/test")
    add_subdirectory(../test test_build)
endif()