#ifndef _CARVE_ASSERT_H_DECLS
#define _CARVE_ASSERT_H_DECLS
{{EXT_OPEN}}void abort(void);
{{EXT_CLOSE}}#if !defined(__cplusplus) && defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L && __STDC_VERSION__ < 202311L
#define static_assert _Static_assert
#endif
#endif
#undef assert
#ifdef NDEBUG
#define assert(expr) ((void)0)
#else
#define assert(expr) ((expr) ? (void)0 : abort())
#endif
