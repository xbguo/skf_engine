#include "skf.h"
#include "skf_ext.h"
#include "skf_int.h"

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>


/* ---- Pass 3: generate name table for dynamic loader ---- */
#define SKF_FUNC0(Name)           {#Name, Name##_ID},
#define SKF_FUNC1(Name, p1)       {#Name, Name##_ID},
#define SKF_FUNC2(Name, p1, p2)   {#Name, Name##_ID},
#define SKF_FUNC3(Name, p1, p2, p3) {#Name, Name##_ID},
#define SKF_FUNC4(Name, p1, p2, p3, p4) {#Name, Name##_ID},
#define SKF_FUNC5(Name, p1, p2, p3, p4, p5) {#Name, Name##_ID},
#define SKF_FUNC6(Name, p1, p2, p3, p4, p5, p6) {#Name, Name##_ID},
#define SKF_FUNC7(Name, p1, p2, p3, p4, p5, p6, p7) {#Name, Name##_ID},
#define SKF_FUNC8(Name, p1, p2, p3, p4, p5, p6, p7, p8) {#Name, Name##_ID},
#define SKF_FUNC9(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9) {#Name, Name##_ID},
#define SKF_FUNC10(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) {#Name, Name##_ID},

static struct SKF_FUNC_NAME_ID skf_func_list[] =
{
#include "skf_funcs.inc"
    {NULL, SKF_FUNCTION_MAX_ID}
};

#undef SKF_FUNC0
#undef SKF_FUNC1
#undef SKF_FUNC2
#undef SKF_FUNC3
#undef SKF_FUNC4
#undef SKF_FUNC5
#undef SKF_FUNC6
#undef SKF_FUNC7
#undef SKF_FUNC8
#undef SKF_FUNC9
#undef SKF_FUNC10


static SKF_LOG_FUNC_PTR skf_engine_log_func = NULL;
static struct SKF_FUNC_TABLE skf_func_table;


void skf_engine_log(const char *fmt, ...)
{
    char logbuf[2048] = {0};
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(logbuf, sizeof(logbuf)-1, fmt, ap);
    va_end(ap);
    if(skf_engine_log_func)
    {
        skf_engine_log_func(logbuf);
    }
    else
    {
        fprintf(stderr, "%s\n", logbuf);
    }
    return;
}

void DEVAPI SKF_SetLogFunction(SKF_LOG_FUNC_PTR logFunc)
{
    skf_engine_log_func = logFunc;
    return;
}

ULONG DEVAPI SKF_LoadLibrary(const char *path)
{
    memset(&skf_func_table, 0, sizeof(skf_func_table));
    lib_handle_t handle = load_skf_library(path);
    if(!handle)
    {
        return SAR_FAIL;
    }

    skf_func_table.skf_lib_handle = handle;
    int index = 0;
    while(skf_func_list[index].func_name)
    {
        const char *name = skf_func_list[index].func_name;
        const int id = skf_func_list[index].func_id;
        skf_func_table.skf_func_addr[id] = get_skf_func_addr(handle, name);
        ++index;
    }
    return SAR_OK;
}

ULONG DEVAPI SKF_UnloadLibrary()
{
    if(skf_func_table.skf_lib_handle)
    {
        unload_skf_library(skf_func_table.skf_lib_handle);
        skf_func_table.skf_lib_handle = NULL;
    }
    memset(skf_func_table.skf_func_addr, 0, sizeof(skf_func_table.skf_func_addr));
    return SAR_OK;
}


/* ---- Pass 4: generate all SKF wrapper functions ---- */
#define SKF_FUNC0(Name) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_0()) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_0()); \
    }

#define SKF_FUNC1(Name, p1) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_1(p1)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_1(p1)); \
    }

#define SKF_FUNC2(Name, p1, p2) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_2(p1, p2)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_2(p1, p2)); \
    }

#define SKF_FUNC3(Name, p1, p2, p3) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_3(p1, p2, p3)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_3(p1, p2, p3)); \
    }

#define SKF_FUNC4(Name, p1, p2, p3, p4) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_4(p1, p2, p3, p4)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_4(p1, p2, p3, p4)); \
    }

#define SKF_FUNC5(Name, p1, p2, p3, p4, p5) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_5(p1, p2, p3, p4, p5)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_5(p1, p2, p3, p4, p5)); \
    }

#define SKF_FUNC6(Name, p1, p2, p3, p4, p5, p6) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_6(p1, p2, p3, p4, p5, p6)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_6(p1, p2, p3, p4, p5, p6)); \
    }

#define SKF_FUNC7(Name, p1, p2, p3, p4, p5, p6, p7) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_7(p1, p2, p3, p4, p5, p6, p7)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_7(p1, p2, p3, p4, p5, p6, p7)); \
    }

#define SKF_FUNC8(Name, p1, p2, p3, p4, p5, p6, p7, p8) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_8(p1, p2, p3, p4, p5, p6, p7, p8)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_8(p1, p2, p3, p4, p5, p6, p7, p8)); \
    }

#define SKF_FUNC9(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9)); \
    }

#define SKF_FUNC10(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) \
    ULONG DEVAPI Name(SKF_DECL_PARAMS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)) \
    { \
        if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR; \
        SKF_PASTE(Name, _PTR) func = (SKF_PASTE(Name, _PTR))skf_func_table.skf_func_addr[SKF_PASTE(Name, _ID)]; \
        if(!func) return SAR_NOTSUPPORTYETERR; \
        return func(SKF_CALL_ARGS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)); \
    }

#include "skf_funcs.inc"

#undef SKF_FUNC0
#undef SKF_FUNC1
#undef SKF_FUNC2
#undef SKF_FUNC3
#undef SKF_FUNC4
#undef SKF_FUNC5
#undef SKF_FUNC6
#undef SKF_FUNC7
#undef SKF_FUNC8
#undef SKF_FUNC9
#undef SKF_FUNC10