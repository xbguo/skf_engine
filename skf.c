#include "skf.h"
#include "skf_ext.h"
#include "skf_int.h"

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

#undef SKF_FUNC_TABLE_ENTRY
#define SKF_FUNC_TABLE_ENTRY(X) {#X, X##_ID}
static struct SKF_FUNC_NAME_ID skf_func_list[] = 
{
    SKF_FUNC_TABLE_ENTRYS,
    {NULL, SKF_FUNCTION_MAX_ID}
};

static SKF_LOG_FUNC_PTR skf_engine_log_func = NULL;
static struct SKF_FUNC_TABLE skf_func_table;


void skf_engine_log(const char *fmt, ...)
{
    char logbuf[2048] = {0};
    va_list ap;
    va_start(ap,fmt);
    vsnprintf(logbuf,sizeof(logbuf)-1,fmt,ap);
    va_end(ap);
    if(skf_engine_log_func)
    {
        skf_engine_log_func(logbuf);
    }
    else
    {
        fprintf(stderr,"%s\n",logbuf);
    }
    return;
}

ULONG DEVAPI SKF_LoadLibrary(const char *path)
{
    memset(&skf_func_table,0,sizeof(skf_func_table));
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
        skf_func_table.skf_func_addr[id] = get_skf_func_addr(handle,name);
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
    memset(skf_func_table.skf_func_addr,0,sizeof(skf_func_table.skf_func_addr));
    return 0;
}


#define GET_SKF_FUNC_ADDR_FROM_TABLE(F,V) if(!skf_func_table.skf_lib_handle) return SAR_NOTINITIALIZEERR;\
                                            F##_PTR V = (F##_PTR)skf_func_table.skf_func_addr[F##_ID];\
                                            if(!V) return SAR_NOTSUPPORTYETERR

/*7.1 device mananger*/

/*GMT_0016 7.1.2*/
ULONG DEVAPI SKF_WaitForDevEvent
(
    LPSTR szDevName,
    ULONG pulDevNameLen,
    ULONG pulEvent
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_WaitForDevEvent,func);
    return func(szDevName,pulDevNameLen,pulEvent);
}

/*GMT_0016 7.1.3*/
ULONG DEVAPI SKF_CancelWaitForDevEvent()
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_CancelWaitForDevEvent,func);
    return func();
}

/*GMT_0016 7.1.4*/
ULONG DEVAPI SKF_EnumDev
(
    BOOL bPresent,
    LPSTR szNameList,
    ULONG *pulSize
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_EnumDev,func);
    return func(bPresent,szNameList,pulSize);
}

/*GMT_0016 7.1.5*/
ULONG DEVAPI SKF_ConnectDev
(
    LPSTR szName,
    DEVHANDLE *phDev
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_ConnectDev,func);
    return func(szName,phDev);
}


/*GMT_0016 7.1.6*/
ULONG DEVAPI SKF_DisConnectDev
(
    DEVHANDLE hDev
)
{
    GET_SKF_FUNC_ADDR_FROM_TABLE(SKF_DisConnectDev,func);
    return func(hDev);
}