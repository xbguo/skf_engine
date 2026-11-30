#include "skf_loader.h"
#include "skf_int.h"

#ifdef WIN32
lib_handle_t load_skf_library(const char *path)
{
    lib_handle_t lib_handle = LoadLibrary(path);
    if(!lib_handle)
    {
        skf_engine_log("LoadLibrary failed for %s, GestLastError = %lu.",path, GetLastError());
    }
    return lib_handle;
}


void *get_skf_func_addr(lib_handle_t handle, const char *funcname)
{
    FARPROC func_addr = GetProcAddress(handle,funcname);
    if(!func_addr)
    {
        skf_engine_log("GetProcAddress failed for %s, GestLastError = %d.",funcname, GetLastError());
    }
    return func_addr;
}

int unload_skf_library(lib_handle_t handle)
{
    if(!FreeLibrary(handle))
    {
        skf_engine_log("FreeLibrary failed, GestLastError = %lu.", (unsigned long)GetLastError());
        return -1;
    }
    return 0;
}
#elif defined(__linux__) || defined(__APPLE__)
lib_handle_t load_skf_library(const char *path)
{
    lib_handle_t lib_handle = dlopen(path, RTLD_NOW);
    if(!lib_handle)
    {
        skf_engine_log("dlopen failed for %s, error = %s.", path, dlerror());
    }
    return lib_handle;
}

void *get_skf_func_addr(lib_handle_t handle, const char *funcname)
{
    dlerror();
    void *func_addr = dlsym(handle, funcname);
    if(!func_addr)
    {
        skf_engine_log("dlsym failed for %s, error = %s.", funcname, dlerror());
    }
    return func_addr;
}

int unload_skf_library(lib_handle_t handle)
{
    if(dlclose(handle) != 0)
    {
        skf_engine_log("dlclose failed, error = %s.", dlerror());
        return -1;
    }
    return 0;
}
#endif