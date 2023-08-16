#ifndef __SKF_EXT_H__
#define __SKF_EXT_H__
#include "skf.h"
typedef int(*SKF_LOG_FUNC_PTR)(const char *log);
ULONG DEVAPI SKF_LoadLibrary(const char *path);
ULONG DEVAPI SKF_UnloadLibrary();
void DEVAPI SKF_SetLogFunction(SKF_LOG_FUNC_PTR logFunc);
#endif /*__SKF_EXT_H__*/