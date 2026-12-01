#ifndef __SKF_LOADER_H__
#define __SKF_LOADER_H__

#if defined(_WIN32)
    #include <Windows.h>
    typedef HMODULE lib_handle_t;
#elif defined(__linux__) || defined(__APPLE__)
    #include <dlfcn.h>
    typedef void * lib_handle_t;
#else
    #error Only support Windows, Linux and macOS.
#endif 

lib_handle_t load_skf_library(const char *path);
void *get_skf_func_addr(lib_handle_t handle, const char *funcname);
int unload_skf_library(lib_handle_t handle);

#endif /*__SKF_LOADER_H__*/