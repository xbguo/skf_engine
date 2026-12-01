#ifndef __SKF_INT_H__
#define __SKF_INT_H__

#include "skf.h"
#include "skf_loader.h"

/* Shared X-Macro helper macros (token pasting, pair extractors, param generators) */
#include "skf_xmacro.h"


/* ====================================================================
 * Pass 1: generate function ID enum
 *
 * Each SKF_FUNCn expands to "Name_ID," so the enum body is just the
 * raw enumerator sequence emitted by the .inc include.
 * ==================================================================== */
#define SKF_FUNC0(Name)           Name##_ID,
#define SKF_FUNC1(Name, p1)       Name##_ID,
#define SKF_FUNC2(Name, p1, p2)   Name##_ID,
#define SKF_FUNC3(Name, p1, p2, p3) Name##_ID,
#define SKF_FUNC4(Name, p1, p2, p3, p4) Name##_ID,
#define SKF_FUNC5(Name, p1, p2, p3, p4, p5) Name##_ID,
#define SKF_FUNC6(Name, p1, p2, p3, p4, p5, p6) Name##_ID,
#define SKF_FUNC7(Name, p1, p2, p3, p4, p5, p6, p7) Name##_ID,
#define SKF_FUNC8(Name, p1, p2, p3, p4, p5, p6, p7, p8) Name##_ID,
#define SKF_FUNC9(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9) Name##_ID,
#define SKF_FUNC10(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) Name##_ID,

enum SKF_FUNC_ID
{
#include "skf_funcs.inc"
    SKF_FUNCTION_MAX_ID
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


/* ====================================================================
 * Pass 2: generate function pointer typedefs
 *
 * Each SKF_FUNCn emits:
 *   typedef ULONG (DEVAPI *Name_PTR)(SKF_DECL_PARAMS_n(p1..pn));
 * ==================================================================== */
#define SKF_FUNC0(Name) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_0());

#define SKF_FUNC1(Name, p1) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_1(p1));

#define SKF_FUNC2(Name, p1, p2) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_2(p1, p2));

#define SKF_FUNC3(Name, p1, p2, p3) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_3(p1, p2, p3));

#define SKF_FUNC4(Name, p1, p2, p3, p4) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_4(p1, p2, p3, p4));

#define SKF_FUNC5(Name, p1, p2, p3, p4, p5) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_5(p1, p2, p3, p4, p5));

#define SKF_FUNC6(Name, p1, p2, p3, p4, p5, p6) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_6(p1, p2, p3, p4, p5, p6));

#define SKF_FUNC7(Name, p1, p2, p3, p4, p5, p6, p7) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_7(p1, p2, p3, p4, p5, p6, p7));

#define SKF_FUNC8(Name, p1, p2, p3, p4, p5, p6, p7, p8) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_8(p1, p2, p3, p4, p5, p6, p7, p8));

#define SKF_FUNC9(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9));

#define SKF_FUNC10(Name, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) \
    typedef ULONG (DEVAPI *SKF_PASTE(Name, _PTR))(SKF_DECL_PARAMS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10));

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


/* ---- Data structures ---- */
struct SKF_FUNC_NAME_ID
{
    const char * const func_name;
    const int func_id;
};

struct SKF_FUNC_TABLE
{
    lib_handle_t skf_lib_handle;
    void *skf_func_addr[SKF_FUNCTION_MAX_ID];
};

void skf_engine_log(const char *fmt, ...);

#endif /*__SKF_INT_H__*/