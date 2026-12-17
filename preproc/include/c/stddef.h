#ifndef _CARVE_STDDEF_H
#define _CARVE_STDDEF_H
typedef {{SIZE_TY}} size_t;
typedef {{PTRDIFF_TY}} ptrdiff_t;
{{WCHAR_DECL}}typedef long double max_align_t;
{{NULL_DEF}}#define offsetof(type, member) __builtin_offsetof(type, member)
#endif
