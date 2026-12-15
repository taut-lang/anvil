#include "abi_types.h"
#include <stdio.h>
#include <string.h>

static int check_canary(const uint8_t *buf, int n, uint8_t expect, const char *label) {
    for (int i = 0; i < n; i++) {
        if (buf[i] != expect) {
            printf("CANARY_FAIL %s[%d]: got 0x%02x expect 0x%02x\n", label, i, buf[i], expect);
            return 1;
        }
    }
    return 0;
}

int main(void) {
    int fails = 0;

    /* 1B */
    struct S1 s1 = { 41 };
    struct S1 r1 = abi_echo_s1(s1);
    printf("S1=%u\n", (unsigned)r1.a);
    if (r1.a != 42) fails++;

    /* 2B */
    struct S2 s2 = { 10, 20 };
    struct S2 r2 = abi_echo_s2(s2);
    printf("S2=%u,%u\n", (unsigned)r2.a, (unsigned)r2.b);
    if (r2.a != 11 || r2.b != 22) fails++;

    /* 3B with stack canary guards around both input and output! */
    struct { uint8_t pre[8]; struct S3 v; uint8_t post[8]; } c3_in, c3_out;
    memset(c3_in.pre, 0xA5, 8); memset(c3_in.post, 0xA5, 8);
    memset(c3_out.pre, 0x5A, 8); memset(c3_out.post, 0x5A, 8);
    c3_in.v.a = 7; c3_in.v.b = 8; c3_in.v.c = 9;
    c3_out.v = abi_echo_s3(c3_in.v);
    fails += check_canary(c3_in.pre, 8, 0xA5, "S3_in.pre");
    fails += check_canary(c3_in.post, 8, 0xA5, "S3_in.post");
    fails += check_canary(c3_out.pre, 8, 0x5A, "S3_out.pre");
    fails += check_canary(c3_out.post, 8, 0x5A, "S3_out.post");
    printf("S3=%u,%u,%u\n", (unsigned)c3_out.v.a, (unsigned)c3_out.v.b, (unsigned)c3_out.v.c);
    if (c3_out.v.a != 8 || c3_out.v.b != 10 || c3_out.v.c != 12) fails++;

    /* 5B with stack canary guards */
    struct { uint8_t pre[8]; struct S5 v; uint8_t post[8]; } c5_out;
    struct S5 s5 = { { 1, 2, 3, 4, 5 } };
    memset(c5_out.pre, 0xB6, 8); memset(c5_out.post, 0xB6, 8);
    c5_out.v = abi_echo_s5(s5);
    fails += check_canary(c5_out.pre, 8, 0xB6, "S5_out.pre");
    fails += check_canary(c5_out.post, 8, 0xB6, "S5_out.post");
    printf("S5=%u,%u,%u,%u,%u\n", c5_out.v.d[0], c5_out.v.d[1], c5_out.v.d[2], c5_out.v.d[3], c5_out.v.d[4]);
    if (c5_out.v.d[0] != 2 || c5_out.v.d[4] != 10) fails++;

    /* 7B with stack canary guards */
    struct { uint8_t pre[8]; struct S7 v; uint8_t post[8]; } c7_out;
    struct S7 s7 = { { 10, 20, 30, 40, 50, 60, 70 } };
    memset(c7_out.pre, 0xC7, 8); memset(c7_out.post, 0xC7, 8);
    c7_out.v = abi_echo_s7(s7);
    fails += check_canary(c7_out.pre, 8, 0xC7, "S7_out.pre");
    fails += check_canary(c7_out.post, 8, 0xC7, "S7_out.post");
    printf("S7=%u,%u\n", (unsigned)c7_out.v.d[0], (unsigned)c7_out.v.d[6]);
    if (c7_out.v.d[0] != 11 || c7_out.v.d[6] != 77) fails++;

    /* 8B */
    struct S8 s8 = { 100, 200 };
    struct S8 r8 = abi_echo_s8(s8);
    printf("S8=%u,%u\n", r8.a, r8.b);
    if (r8.a != 110 || r8.b != 220) fails++;

    /* 9B with stack canary guards */
    struct { uint8_t pre[8]; struct S9 v; uint8_t post[8]; } c9_out;
    struct S9 s9 = { { 1, 2, 3, 4, 5, 6, 7, 8, 9 } };
    memset(c9_out.pre, 0xD8, 8); memset(c9_out.post, 0xD8, 8);
    c9_out.v = abi_echo_s9(s9);
    fails += check_canary(c9_out.pre, 8, 0xD8, "S9_out.pre");
    fails += check_canary(c9_out.post, 8, 0xD8, "S9_out.post");
    printf("S9=%u,%u\n", (unsigned)c9_out.v.d[0], (unsigned)c9_out.v.d[8]);
    if (c9_out.v.d[0] != 2 || c9_out.v.d[8] != 18) fails++;

    /* 12B with stack canary guards */
    struct { uint8_t pre[8]; struct S12 v; uint8_t post[8]; } c12_out;
    struct S12 s12 = { 1, 2, 3 };
    memset(c12_out.pre, 0xE9, 8); memset(c12_out.post, 0xE9, 8);
    c12_out.v = abi_echo_s12(s12);
    fails += check_canary(c12_out.pre, 8, 0xE9, "S12_out.pre");
    fails += check_canary(c12_out.post, 8, 0xE9, "S12_out.post");
    printf("S12=%u,%u,%u\n", c12_out.v.a, c12_out.v.b, c12_out.v.c);
    if (c12_out.v.a != 101 || c12_out.v.b != 202 || c12_out.v.c != 303) fails++;

    /* 15B with stack canary guards */
    struct { uint8_t pre[8]; struct S15 v; uint8_t post[8]; } c15_out;
    struct S15 s15 = { { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 } };
    memset(c15_out.pre, 0xF1, 8); memset(c15_out.post, 0xF1, 8);
    c15_out.v = abi_echo_s15(s15);
    fails += check_canary(c15_out.pre, 8, 0xF1, "S15_out.pre");
    fails += check_canary(c15_out.post, 8, 0xF1, "S15_out.post");
    printf("S15=%u,%u\n", (unsigned)c15_out.v.d[0], (unsigned)c15_out.v.d[14]);
    if (c15_out.v.d[0] != 2 || c15_out.v.d[14] != 30) fails++;

    /* 16B */
    struct S16 s16 = { 11111, 22222 };
    struct S16 r16 = abi_echo_s16(s16);
    printf("S16=%llu,%llu\n", (unsigned long long)r16.a, (unsigned long long)r16.b);
    if (r16.a != 12111 || r16.b != 24222) fails++;

    /* 24B & 64B by-value parameters (and verify caller copy immutability!) */
    struct S24 s24 = { 10, 20, 30 };
    uint64_t sum24 = abi_sum_s24(s24);
    printf("S24=%llu,%llu\n", (unsigned long long)sum24, (unsigned long long)s24.a);
    if (sum24 != 280 || s24.a != 10) fails++;

    struct S64 s64 = { { 1, 2, 3, 4, 5, 6, 7, 8 } };
    uint64_t sum64 = abi_sum_s64(s64);
    printf("S64=%llu,%llu\n", (unsigned long long)sum64, (unsigned long long)s64.a[0]);
    if (sum64 != 204 || s64.a[0] != 1) fails++;

    /* Nested */
    struct Nested n = { { 4, 5, 6 }, 0xAA, 1000 };
    struct Nested rn = abi_echo_nested(n);
    printf("NESTED=%u,%u,%u,%u,%u\n", rn.inner.a, rn.inner.b, rn.inner.c, rn.tag, rn.val);
    if (rn.inner.a != 5 || rn.inner.b != 7 || rn.inner.c != 9 || rn.tag != 0xFF || rn.val != 1077) fails++;

    /* Mixed FP/Int */
    struct MixedFI mfi = { 3.25, 10 };
    struct MixedFI rmfi = abi_echo_mixed_fi(mfi);
    printf("MFI=%.2f,%d\n", rmfi.x, rmfi.y);
    if (rmfi.x != 4.75 || rmfi.y != 52) fails++;

    struct MixedIF mif = { 7, 2.5 };
    struct MixedIF rmif = abi_echo_mixed_if(mif);
    printf("MIF=%d,%.2f\n", rmif.y, rmif.x);
    if (rmif.y != 106 || rmif.x != 5.0) fails++;

    /* HFAs */
    struct HfaF1 rf1 = abi_echo_hfaf1((struct HfaF1){ 1.5f });
    struct HfaF2 rf2 = abi_echo_hfaf2((struct HfaF2){ 1.0f, 2.0f });
    struct HfaF3 rf3 = abi_echo_hfaf3((struct HfaF3){ 1.0f, 2.0f, 3.0f });
    struct HfaF4 rf4 = abi_echo_hfaf4((struct HfaF4){ 1.0f, 2.0f, 3.0f, 4.0f });
    struct HfaF4Arr rfa = abi_echo_hfaf4_arr((struct HfaF4Arr){ { 1.0f, 2.0f, 3.0f, 4.0f } });
    struct HfaF4Nested rfn = abi_echo_hfaf4_nested((struct HfaF4Nested){ { 5.0f, 6.0f }, { 7.0f, 8.0f } });
    struct HfaD1 rd1 = abi_echo_hfad1((struct HfaD1){ 1.0 });
    struct HfaD2 rd2 = abi_echo_hfad2((struct HfaD2){ 1.0, 2.0 });
    struct HfaD3 rd3 = abi_echo_hfad3((struct HfaD3){ 1.0, 2.0, 3.0 });
    struct HfaD4 rd4 = abi_echo_hfad4((struct HfaD4){ 1.0, 2.0, 3.0, 4.0 });
    printf("HFA_F=%.1f|%.1f,%.1f|%.1f,%.1f,%.1f|%.1f,%.1f,%.1f,%.1f\n",
           rf1.a, rf2.a, rf2.b, rf3.a, rf3.b, rf3.c, rf4.a, rf4.b, rf4.c, rf4.d);
    printf("HFA_ARR=%.1f,%.1f,%.1f,%.1f\n", rfa.v[0], rfa.v[1], rfa.v[2], rfa.v[3]);
    printf("HFA_NEST=%.1f,%.1f,%.1f,%.1f\n", rfn.lo.a, rfn.lo.b, rfn.hi.a, rfn.hi.b);
    printf("HFA_D=%.2f|%.2f,%.2f|%.2f,%.2f,%.2f|%.2f,%.2f,%.2f,%.2f\n",
           rd1.a, rd2.a, rd2.b, rd3.a, rd3.b, rd3.c, rd4.a, rd4.b, rd4.c, rd4.d);
    if (rfa.v[0] != 11.0f || rfa.v[3] != 44.0f) fails++;
    if (rfn.lo.a != 6.0f || rfn.hi.b != 12.0f) fails++;
    if (rd4.d != 9.0) fails++;

    /* Bitfields */
    struct BfSysv bfs;
    bfs.b = 1; bfs.c = 77;
    struct BfMulti bfm;
    bfm.a = 5; bfm.b = -3; bfm.c = 300; bfm.tail = 12;
    int bf_res = abi_check_bf_layout(bfs, bfm);
    printf("BF=%d,%d,%d\n", (int)sizeof(struct BfSysv), (int)offsetof(struct BfSysv, c), bf_res);
    if (sizeof(struct BfSysv) != 4 || offsetof(struct BfSysv, c) != 1) fails++;

    /* Unions */
    union U8 u8; u8.p.lo = 100; u8.p.hi = 200;
    union U8 ru8 = abi_echo_u8(u8);
    printf("U8=%u,%u\n", (unsigned)ru8.p.lo, (unsigned)ru8.p.hi);
    if (ru8.p.lo != 103 || ru8.p.hi != 205) fails++;

    union U16 u16; u16.u[0] = 0x1122334455667700ULL; u16.u[1] = 10;
    union U16 ru16 = abi_echo_u16(u16);
    printf("U16=%llx,%llx\n", (unsigned long long)ru16.u[0], (unsigned long long)ru16.u[1]);
    if (ru16.u[0] != 0x88ULL || ru16.u[1] != 0x12345682ULL) fails++;

    /* Indirect function-pointer calls with aggregates */
    struct S3 ir3 = abi_invoke_s3(abi_echo_s3, c3_in.v);
    struct S12 ir12 = abi_invoke_s12(abi_echo_s12, s12);
    struct HfaF4Arr irfa = abi_invoke_hfaf4_arr(abi_echo_hfaf4_arr, (struct HfaF4Arr){ { 2.0f, 4.0f, 6.0f, 8.0f } });
    uint64_t ir24 = abi_invoke_s24_sum(abi_sum_s24, s24);
    printf("IND=%u,%u,%u|%u,%u,%u|%.1f,%.1f|%llu\n",
           ir3.a, ir3.b, ir3.c, ir12.a, ir12.b, ir12.c, irfa.v[0], irfa.v[3], (unsigned long long)ir24);
    if (ir3.c != 12 || ir12.c != 303 || irfa.v[3] != 48.0f || ir24 != 280) fails++;

    /* Cross-TU native variadic call into Clang-compiled callee */
    int vas = abi_clang_va_sum(5, 10, 20, 30, 40, 50);
    double vam = abi_clang_va_mixed(3, 1.5, 2.25, 3.75);
    printf("VA=%d,%.2f\n", vas, vam);
    if (vas != 150 || vam != 7.50) fails++;

    return fails;
}
