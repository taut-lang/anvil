#ifndef CARVE_ABI_ORACLE_TYPES_H
#define CARVE_ABI_ORACLE_TYPES_H

#include <stdint.h>
#include <stddef.h>

struct S1  { uint8_t a; };
struct S2  { uint8_t a, b; };
struct S3  { uint8_t a, b, c; };
struct S5  { uint8_t d[5]; };
struct S7  { uint8_t d[7]; };
struct S8  { uint32_t a, b; };
struct S9  { uint8_t d[9]; };
struct S12 { uint32_t a, b, c; };
struct S15 { uint8_t d[15]; };
struct S16 { uint64_t a, b; };
struct S24 { uint64_t a, b, c; };
struct S64 { uint64_t a[8]; };

struct Nested {
    struct S3 inner;
    uint8_t tag;
    uint32_t val;
};

struct MixedFI {
    double x;
    int y;
};

struct MixedIF {
    int y;
    double x;
};

struct HfaF1 { float a; };
struct HfaF2 { float a, b; };
struct HfaF3 { float a, b, c; };
struct HfaF4 { float a, b, c, d; };
struct HfaF4Arr { float v[4]; };
struct HfaF4Nested { struct HfaF2 lo; struct HfaF2 hi; };

struct HfaD1 { double a; };
struct HfaD2 { double a, b; };
struct HfaD3 { double a, b, c; };
struct HfaD4 { double a, b, c, d; };

struct BfSysv {
    unsigned b : 1;
    char c;
};

struct BfMulti {
    unsigned a : 3;
    int b : 5;
    unsigned c : 9;
    char tail;
};

union U8 {
    uint32_t u;
    float f;
    struct { uint16_t lo; uint16_t hi; } p;
};

union U16 {
    double d[2];
    uint64_t u[2];
};

struct S1  abi_echo_s1(struct S1 x);
struct S2  abi_echo_s2(struct S2 x);
struct S3  abi_echo_s3(struct S3 x);
struct S5  abi_echo_s5(struct S5 x);
struct S7  abi_echo_s7(struct S7 x);
struct S8  abi_echo_s8(struct S8 x);
struct S9  abi_echo_s9(struct S9 x);
struct S12 abi_echo_s12(struct S12 x);
struct S15 abi_echo_s15(struct S15 x);
struct S16 abi_echo_s16(struct S16 x);

uint64_t abi_sum_s24(struct S24 x);
uint64_t abi_sum_s64(struct S64 x);
struct Nested abi_echo_nested(struct Nested x);
struct MixedFI abi_echo_mixed_fi(struct MixedFI x);
struct MixedIF abi_echo_mixed_if(struct MixedIF x);

struct HfaF1 abi_echo_hfaf1(struct HfaF1 x);
struct HfaF2 abi_echo_hfaf2(struct HfaF2 x);
struct HfaF3 abi_echo_hfaf3(struct HfaF3 x);
struct HfaF4 abi_echo_hfaf4(struct HfaF4 x);
struct HfaF4Arr abi_echo_hfaf4_arr(struct HfaF4Arr x);
struct HfaF4Nested abi_echo_hfaf4_nested(struct HfaF4Nested x);
struct HfaD1 abi_echo_hfad1(struct HfaD1 x);
struct HfaD2 abi_echo_hfad2(struct HfaD2 x);
struct HfaD3 abi_echo_hfad3(struct HfaD3 x);
struct HfaD4 abi_echo_hfad4(struct HfaD4 x);

int abi_check_bf_layout(struct BfSysv s, struct BfMulti m);
union U8 abi_echo_u8(union U8 x);
union U16 abi_echo_u16(union U16 x);

/* Indirect function-pointer callbacks */
typedef struct S3 (*fn_s3_t)(struct S3);
typedef struct S12 (*fn_s12_t)(struct S12);
typedef struct HfaF4Arr (*fn_hfaf4_arr_t)(struct HfaF4Arr);
typedef uint64_t (*fn_s24_sum_t)(struct S24);

struct S3 abi_invoke_s3(fn_s3_t fn, struct S3 x);
struct S12 abi_invoke_s12(fn_s12_t fn, struct S12 x);
struct HfaF4Arr abi_invoke_hfaf4_arr(fn_hfaf4_arr_t fn, struct HfaF4Arr x);
uint64_t abi_invoke_s24_sum(fn_s24_sum_t fn, struct S24 x);

/* External Clang-compiled variadic callee */
int abi_clang_va_sum(int count, ...);
double abi_clang_va_mixed(int n, ...);

#endif
