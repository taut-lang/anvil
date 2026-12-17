#ifndef _CARVE_CXXABI_H
#define _CARVE_CXXABI_H
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
namespace __cxxabiv1 {
inline void _carve_sb_push(char* buf, size_t& len, size_t cap, const char* s, size_t n) {
    for (size_t i = 0; i < n && len + 1 < cap; ++i) buf[len++] = s[i];
    buf[len] = 0;
}
inline void _carve_sb_str(char* buf, size_t& len, size_t cap, const char* s) {
    while (*s && len + 1 < cap) buf[len++] = *s++;
    buf[len] = 0;
}
inline bool _carve_dm_type(const char* s, size_t& p, char* out, size_t& ol, size_t cap) {
    char c = s[p];
    if (c == 0) return false;
    if (c == 'P') { p += 1; if (!_carve_dm_type(s, p, out, ol, cap)) return false; _carve_sb_str(out, ol, cap, "*"); return true; }
    if (c == 'R') { p += 1; if (!_carve_dm_type(s, p, out, ol, cap)) return false; _carve_sb_str(out, ol, cap, "&"); return true; }
    if (c == 'O') { p += 1; if (!_carve_dm_type(s, p, out, ol, cap)) return false; _carve_sb_str(out, ol, cap, "&&"); return true; }
    if (c == 'K') { p += 1; _carve_sb_str(out, ol, cap, "const "); return _carve_dm_type(s, p, out, ol, cap); }
    if (c == 'N') {
        p += 1; int cnt = 0;
        while (s[p] >= '0' && s[p] <= '9') {
            size_t n = 0; while (s[p] >= '0' && s[p] <= '9') { n = n * 10 + (size_t)(s[p++] - '0'); }
            if (cnt > 0) _carve_sb_str(out, ol, cap, "::");
            _carve_sb_push(out, ol, cap, s + p, n); p += n; cnt += 1;
        }
        if (s[p] != 'E') return false; p += 1; return cnt > 0;
    }
    if (c >= '0' && c <= '9') {
        size_t n = 0; while (s[p] >= '0' && s[p] <= '9') { n = n * 10 + (size_t)(s[p++] - '0'); }
        _carve_sb_push(out, ol, cap, s + p, n); p += n; return n > 0;
    }
    p += 1;
    const char* tn = nullptr;
    if (c == 'v') tn = "void"; else if (c == 'b') tn = "bool"; else if (c == 'c') tn = "char";
    else if (c == 's') tn = "short"; else if (c == 'i') tn = "int"; else if (c == 'j') tn = "unsigned int";
    else if (c == 'l') tn = "long"; else if (c == 'm') tn = "unsigned long";
    else if (c == 'x') tn = "long long"; else if (c == 'y') tn = "unsigned long long";
    else if (c == 'f') tn = "float"; else if (c == 'd') tn = "double";
    if (!tn) return false;
    _carve_sb_str(out, ol, cap, tn); return true;
}
inline char* __cxa_demangle(const char* mangled, char* out_buf, size_t* length, int* status) {
    if (!mangled || mangled[0] != '_' || mangled[1] != 'Z') {
        if (status) *status = -2;
        return nullptr;
    }
    size_t cap = (out_buf && length && *length > 0) ? *length : 256;
    char* dst = out_buf ? out_buf : (char*)malloc(cap);
    size_t ol = 0; dst[0] = 0;
    size_t p = 2;
    if (mangled[2] == 'T' && (mangled[3] == 'V' || mangled[3] == 'I' || mangled[3] == 'S')) {
        _carve_sb_str(dst, ol, cap, mangled[3] == 'V' ? "vtable for " : (mangled[3] == 'I' ? "typeinfo for " : "typeinfo name for "));
        p = 4;
        if (!_carve_dm_type(mangled, p, dst, ol, cap)) { if (!out_buf) free(dst); if (status) *status = -2; return nullptr; }
        if (length) *length = ol; if (status) *status = 0; return dst;
    }
    bool is_const = false;
    if (mangled[p] == 'N') {
        p += 1;
        if (mangled[p] == 'K') { is_const = true; p += 1; }
        int cnt = 0;
        while (mangled[p] >= '0' && mangled[p] <= '9') {
            size_t n = 0; while (mangled[p] >= '0' && mangled[p] <= '9') { n = n * 10 + (size_t)(mangled[p++] - '0'); }
            if (cnt > 0) _carve_sb_str(dst, ol, cap, "::");
            _carve_sb_push(dst, ol, cap, mangled + p, n); p += n; cnt += 1;
        }
        if (mangled[p] != 'E') { if (!out_buf) free(dst); if (status) *status = -2; return nullptr; }
        p += 1;
    } else if (mangled[p] >= '0' && mangled[p] <= '9') {
        size_t n = 0; while (mangled[p] >= '0' && mangled[p] <= '9') { n = n * 10 + (size_t)(mangled[p++] - '0'); }
        _carve_sb_push(dst, ol, cap, mangled + p, n); p += n;
    }
    if (mangled[p] != 0) {
        _carve_sb_str(dst, ol, cap, "(");
        if (!(mangled[p] == 'v' && mangled[p + 1] == 0)) {
            int pc = 0;
            while (mangled[p] != 0) {
                if (pc > 0) _carve_sb_str(dst, ol, cap, ", ");
                if (!_carve_dm_type(mangled, p, dst, ol, cap)) { if (!out_buf) free(dst); if (status) *status = -2; return nullptr; }
                pc += 1;
            }
        }
        _carve_sb_str(dst, ol, cap, ")");
        if (is_const) _carve_sb_str(dst, ol, cap, " const");
    }
    if (length) *length = ol;
    if (status) *status = 0;
    return dst;
}
inline void __cxa_pure_virtual() { __builtin_trap(); }
}
namespace abi = __cxxabiv1;
#endif
