#ifndef __SKF_XMACRO_H__
#define __SKF_XMACRO_H__

/*
 * X-Macro preprocessor machinery — shared by skf.h (public prototypes),
 * skf_int.h (private enum + typedef), and skf.c (wrapper dispatch).
 *
 * Each entry in skf_funcs.inc has the format:
 *   SKF_FUNCn(Name, (TYPE1, name1), (TYPE2, name2), ..., (TYPEn, namen))
 *
 * This numbered-macro approach avoids PP_NARG portability issues with MSVC
 * and provides O(1) direct dispatch without variadic macro trickery.
 */

/* ---- Token pasting helpers ---- */
#define SKF_PASTE(a, b) SKF_PASTE_I(a, b)
#define SKF_PASTE_I(a, b) a##b

/* ---- (TYPE, name) pair extractors ---- */
#define SKF_PAIR_TYPE(pair) SKF_PAIR_TYPE_I pair
#define SKF_PAIR_TYPE_I(type, name) type
#define SKF_PAIR_NAME(pair) SKF_PAIR_NAME_I pair
#define SKF_PAIR_NAME_I(type, name) name

/*
 * ---- Declaration / Call parameter generators ----
 *
 * For each arity n (0..10), two companion macro sets:
 *   SKF_DECL_PARAMS_n(p1..pn) -> "TYPE1 name1, TYPE2 name2, ..."
 *   SKF_CALL_ARGS_n(p1..pn)   -> "name1, name2, ..."
 */

/* ---- 0-param ---- */
#define SKF_DECL_PARAMS_0() void
#define SKF_CALL_ARGS_0()

/* ---- 1-param ---- */
#define SKF_DECL_PARAMS_1(p1) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1)
#define SKF_CALL_ARGS_1(p1) \
    SKF_PAIR_NAME(p1)

/* ---- 2-param ---- */
#define SKF_DECL_PARAMS_2(p1, p2) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2)
#define SKF_CALL_ARGS_2(p1, p2) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2)

/* ---- 3-param ---- */
#define SKF_DECL_PARAMS_3(p1, p2, p3) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3)
#define SKF_CALL_ARGS_3(p1, p2, p3) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), SKF_PAIR_NAME(p3)

/* ---- 4-param ---- */
#define SKF_DECL_PARAMS_4(p1, p2, p3, p4) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4)
#define SKF_CALL_ARGS_4(p1, p2, p3, p4) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4)

/* ---- 5-param ---- */
#define SKF_DECL_PARAMS_5(p1, p2, p3, p4, p5) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5)
#define SKF_CALL_ARGS_5(p1, p2, p3, p4, p5) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5)

/* ---- 6-param ---- */
#define SKF_DECL_PARAMS_6(p1, p2, p3, p4, p5, p6) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5), \
    SKF_PAIR_TYPE(p6) SKF_PAIR_NAME(p6)
#define SKF_CALL_ARGS_6(p1, p2, p3, p4, p5, p6) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5), SKF_PAIR_NAME(p6)

/* ---- 7-param ---- */
#define SKF_DECL_PARAMS_7(p1, p2, p3, p4, p5, p6, p7) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5), \
    SKF_PAIR_TYPE(p6) SKF_PAIR_NAME(p6), \
    SKF_PAIR_TYPE(p7) SKF_PAIR_NAME(p7)
#define SKF_CALL_ARGS_7(p1, p2, p3, p4, p5, p6, p7) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5), SKF_PAIR_NAME(p6), \
    SKF_PAIR_NAME(p7)

/* ---- 8-param ---- */
#define SKF_DECL_PARAMS_8(p1, p2, p3, p4, p5, p6, p7, p8) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5), \
    SKF_PAIR_TYPE(p6) SKF_PAIR_NAME(p6), \
    SKF_PAIR_TYPE(p7) SKF_PAIR_NAME(p7), \
    SKF_PAIR_TYPE(p8) SKF_PAIR_NAME(p8)
#define SKF_CALL_ARGS_8(p1, p2, p3, p4, p5, p6, p7, p8) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5), SKF_PAIR_NAME(p6), \
    SKF_PAIR_NAME(p7), SKF_PAIR_NAME(p8)

/* ---- 9-param ---- */
#define SKF_DECL_PARAMS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5), \
    SKF_PAIR_TYPE(p6) SKF_PAIR_NAME(p6), \
    SKF_PAIR_TYPE(p7) SKF_PAIR_NAME(p7), \
    SKF_PAIR_TYPE(p8) SKF_PAIR_NAME(p8), \
    SKF_PAIR_TYPE(p9) SKF_PAIR_NAME(p9)
#define SKF_CALL_ARGS_9(p1, p2, p3, p4, p5, p6, p7, p8, p9) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5), SKF_PAIR_NAME(p6), \
    SKF_PAIR_NAME(p7), SKF_PAIR_NAME(p8), \
    SKF_PAIR_NAME(p9)

/* ---- 10-param ---- */
#define SKF_DECL_PARAMS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) \
    SKF_PAIR_TYPE(p1) SKF_PAIR_NAME(p1), \
    SKF_PAIR_TYPE(p2) SKF_PAIR_NAME(p2), \
    SKF_PAIR_TYPE(p3) SKF_PAIR_NAME(p3), \
    SKF_PAIR_TYPE(p4) SKF_PAIR_NAME(p4), \
    SKF_PAIR_TYPE(p5) SKF_PAIR_NAME(p5), \
    SKF_PAIR_TYPE(p6) SKF_PAIR_NAME(p6), \
    SKF_PAIR_TYPE(p7) SKF_PAIR_NAME(p7), \
    SKF_PAIR_TYPE(p8) SKF_PAIR_NAME(p8), \
    SKF_PAIR_TYPE(p9) SKF_PAIR_NAME(p9), \
    SKF_PAIR_TYPE(p10) SKF_PAIR_NAME(p10)
#define SKF_CALL_ARGS_10(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10) \
    SKF_PAIR_NAME(p1), SKF_PAIR_NAME(p2), \
    SKF_PAIR_NAME(p3), SKF_PAIR_NAME(p4), \
    SKF_PAIR_NAME(p5), SKF_PAIR_NAME(p6), \
    SKF_PAIR_NAME(p7), SKF_PAIR_NAME(p8), \
    SKF_PAIR_NAME(p9), SKF_PAIR_NAME(p10)

#endif /* __SKF_XMACRO_H__ */