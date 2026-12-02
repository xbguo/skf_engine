add_executable(skf_browser
    skf_browser_ctx.c
    skf_browser_cmd.c
)

if(MSVC)
    target_compile_definitions(skf_browser PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
    target_compile_options(skf_browser PRIVATE /utf-8)
endif()

target_link_libraries(skf_browser PRIVATE skf_wrapper)

if(UNIX)
    target_link_libraries(skf_browser PRIVATE dl)
endif()