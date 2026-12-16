/* std-parity: std=c17 */
/* Regression suite covering P0-01..P0-05, P0-08..P0-10, P1-01..P1-05, P1-12, P1-16, P2-06 */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

/* P0-01: bitfield LHS single evaluation */
struct BfSingle { unsigned x : 3; unsigned y : 5; };
static struct BfSingle bf_arr[4];
static int bf_idx = 0;
static int test_p001(void) {
    bf_idx = 0;
    bf_arr[0].x = 0; bf_arr[0].y = 0;
    bf_arr[1].x = 0; bf_arr[1].y = 0;
    bf_arr[bf_idx++].x = 5;
    bf_arr[bf_idx++].x += 3;
    return bf_idx * 100 + (int)bf_arr[0].x * 10 + (int)bf_arr[1].x;
}

/* P0-02..P0-05: odd-sized & large structs + indirect fn ptrs + HFA arrays */
struct S3  { char a, b, c; };
struct S5  { char b[5]; };
struct S7  { char b[7]; };
struct S12 { int a, b, c; };
struct S24 { long long a, b, c; };
struct HfaArr { float v[3]; };

static struct S3  mk3(struct S3 s)   { struct S3 r = { (char)(s.a+1), (char)(s.b+2), (char)(s.c+3) }; return r; }
static struct S5  mk5(struct S5 s)   { s.b[0] += 1; s.b[4] += 5; return s; }
static struct S7  mk7(struct S7 s)   { s.b[0] += 2; s.b[6] += 7; return s; }
static struct S12 mk12(struct S12 s) { struct S12 r = { s.a+10, s.b+20, s.c+30 }; return r; }
static struct S24 mk24(struct S24 s) { struct S24 r = { s.a+1, s.b+2, s.c+3 }; return r; }
static struct HfaArr mkhfa(struct HfaArr h) { h.v[0] += 1.0f; h.v[1] += 2.0f; h.v[2] += 3.0f; return h; }

/* P0-08: SysV/AAPCS64 bitfield layout */
struct BfLayout1 { unsigned b : 1; char c; };
struct BfLayout2 { unsigned a : 3; unsigned : 0; char c; };

/* P0-09: static float/int/_Bool initializers */
static double g_d = -1.5;
static float  g_f = -1.75f;
static int    g_i = 1.5;
static _Bool  g_b2 = 2;
static _Bool  g_b256 = 256;

/* P0-10: C11 _Atomic implicit RMW (int, float, double, _Bool) */
static _Atomic int g_atom = 10;
static _Atomic float g_af = 1.5f;
static _Atomic double g_ad = 10.25;
static _Atomic _Bool g_ab = 1;
static int test_p010(void) {
    int old1 = g_atom++;
    g_atom += 5;
    int cur = ++g_atom;
    g_atom -= 2;
    g_af += 2.25f;
    float old_f = g_af++;
    g_ad -= 0.75;
    double cur_d = ++g_ad;
    g_ab &= 2;
    int b0 = (int)g_ab;
    g_ab |= 1;
    int b1 = (int)g_ab;
    return old1 * 10000 + cur * 100 + g_atom
        + (old_f == 3.75f && g_af == 4.75f ? 1 : 0)
        + (cur_d == 10.5 && b0 == 0 && b1 == 1 ? 2 : 0);
}

/* P1-01: compound arithmetic usual conversions + shift truncation + mixed __int128 */
static int test_p101(void) {
    int x = -3;
    x /= 2u;
    int y = 3;
    y *= 0.5;
    unsigned char uc = 128;
    int sh_res = (uc <<= 1);
    int w128 = 12;
    w128 /= (__int128)3;
    return (x == 2147483646 ? 10 : 0) + y + (sh_res == 0 && uc == 0 ? 100 : 0) + w128 * 1000;
}

/* P1-02: constant evaluation width, unsuffixed hex, cond UAC, binary32 float+int */
enum {
    E_P102_A = (-1 < 1u),
    E_P102_B = ((~0u >> 31) == 1),
    E_P102_HEX = (-1 < 0xffffffff),
    E_P102_COND = ((1 ? -1 : 1u) < 0),
    E_P102_F32 = (16777216.0f + 1 == 16777216.0)
};

/* P1-03: narrow unsigned bitfield integer promotion (rel, unary, compound) */
struct BfPromo { unsigned b : 3; };
static int test_p103(struct BfPromo s) {
    int r1 = (s.b < -1);
    int r2 = (-s.b < 0);
    s.b = 6;
    s.b /= -2;
    return r1 * 100 + r2 * 10 + (int)s.b;
}

/* P1-04: long double layout parity */
static int test_p104(void) { return sizeof(long double) == __SIZEOF_LONG_DOUBLE__; }

/* P1-05: fixed outer dim wrapping inner VLA + single dim eval + sizeof VLA operand eval */
static int vla_evals = 0;
static int vla_bump(int n) { vla_evals += 1; return n; }
static int test_p105(int n) {
    int a[2][vla_bump(n)];
    int s1 = (int)sizeof a;
    int s2 = (int)sizeof a;
    int idx = 0;
    int s3 = (int)sizeof a[idx++];
    a[1][n - 1] = 42;
    return vla_evals * 100000 + s1 * 1000 + s2 * 10 + (a[1][n - 1] == 42) + idx * 100 + (s3 == n * (int)sizeof(int));
}

/* P1-12 / F1 / F2 / F3: wide & UTF string prefixes, escapes, surrogate pairs, interning isolation */
static int test_p112(void) {
    const wchar_t *wp = L"AB";
    const uint16_t *u16_hex = u"\x1234";
    const uint32_t *u32_ucn = U"\U0001F600";
    const unsigned char *u8_ucn = (const unsigned char *)u8"\u00E9";
    uint16_t s16[] = u"\U0001F600";
    const char *narrow_col = "\001u2:A";
    const uint16_t *wide_col = u"A";
    int ok = (wp[0] == 65 && wp[1] == 66 && wp[2] == 0)
        && (u16_hex[0] == 0x1234 && u16_hex[1] == 0)
        && (u32_ucn[0] == 0x1F600u && u32_ucn[1] == 0)
        && (u8_ucn[0] == 0xC3 && u8_ucn[1] == 0xA9 && u8_ucn[2] == 0)
        && (sizeof(s16) == 6 && s16[0] == 0xD83D && s16[1] == 0xDE00 && s16[2] == 0)
        && (narrow_col[0] == 1 && narrow_col[1] == 'u' && wide_col[0] == 'A' && wide_col[1] == 0);
    return (int)sizeof(L"A") * 10000 + (int)sizeof(u"AB") * 100 + (int)sizeof(U"ABC") + ok;
}

/* P1-16: large zero-initialized BSS */
static char big_bss[16777216];

/* P2-06 / F4: global _Generic selection including unary `!` and conditional expressions */
static int g_gen_d = _Generic(1.0, int: 1, double: 2);
static int g_gen_i = _Generic(1, int: 10, double: 20);
static int g_gen_not = _Generic(!1.0, int: 1, double: 2);
static int g_gen_cond = _Generic(1 ? 1.0f : 2.0, float: 1, double: 2);

/* R2 & R4 regressions: static _Bool bitfield normalization (incl. nested designators), RHS bitfield promotion,
 * mixed signed __int128 x float/double arithmetic/comparison/exact single-rounding, __int128 indexing,
 * local _Static_assert(_Generic(local_var, ...)), and wide/concatenated U"\x110000" / U"" "\x1234"! */
struct BoolBfR2 { _Bool x : 1; _Bool y : 1; };
static struct BoolBfR2 g_bbf_r2 = { 2, 0 };
struct NestedBoolBfWrap { struct BoolBfR2 s; };
static struct NestedBoolBfWrap g_nbf_r4 = { .s.x = 1, .s.y = 2 };
static struct NestedBoolBfWrap g_nbf_flt_r5 = { .s.x = 0.5, .s.y = 0.0 };
struct SmallAlR5 { char c; };
struct U64BfR6 { unsigned long long v : 64; };
static struct U64BfR6 g_u64bf_r6 = { 9223372036854779904.0 };

static int test_r2_c_soundness(double local_d) {
    _Static_assert(_Generic(local_d, double: 1, default: 0), "local _Generic in _Static_assert");
    struct BfPromo bp;
    bp.b = 2;
    int n = -6;
    n /= bp.b; /* unsigned b:3 promotes to int -> signed division -6 / 2 == -3 */
    __int128 neg128 = -1;
    neg128 *= 2.0; /* exact signed __int128 -> double -> __int128 == -2 */
    __int128 nx = -1;
    double prod_fp = nx * 0.5;
    float prod_f32 = nx * 0.5f;
    int fp_cmp = (nx < 0.5) && (nx > -2.0) && !(nx > 0.5) && (prod_f32 == -0.5f) && (nx < 0.5f);
    __int128 exact_rnd = -(((__int128)1 << 117) + ((__int128)1 << 64) + 1);
    double exact_d = (double)exact_rnd;
    /* Exact single-rounded __int128 -> float (F32) across 55-bit & 65-bit double-rounding traps! */
    __int128 f32_a = (((__int128)1 << 54) + ((__int128)1 << 30) + 1);
    __int128 f32_b = (((__int128)1 << 64) + ((__int128)1 << 40) + 1);
    __int128 f32_tie_a = (((__int128)1 << 54) + ((__int128)1 << 30));
    __int128 f32_tie_b = (((__int128)1 << 64) + ((__int128)1 << 40));
    int exact_ok = (exact_d == -0x1.0000000000001p+117)
        && ((float)f32_a == 0x1.000002p+54f)
        && ((float)(-f32_a) == -0x1.000002p+54f)
        && ((float)f32_b == 0x1.000002p+64f)
        && ((float)(-f32_b) == -0x1.000002p+64f)
        && ((float)f32_tie_a == 0x1p+54f)
        && ((float)f32_tie_b == 0x1p+64f);
    int arr4[4] = { 10, 20, 30, 40 };
    __int128 idx128 = 2;
    int *ap = arr4;
    ap += idx128;
    int v_padd = *ap;
    ap -= (__int128)1;
    int v_psub = *ap;
    int idx_ok = (arr4[idx128] == 30 && *(arr4 + idx128) == 30 && *(arr4 + 3 - (__int128)1) == 30
        && v_padd == 30 && v_psub == 20);
    const uint32_t *u32_hi = U"\x110000";
    const uint32_t *u32_cat1 = U"" "\x1234";
    const uint32_t *u32_cat2 = "\x1234" U"";
    int hi_ok = (u32_hi[0] == 0x110000u && u32_hi[1] == 0
        && u32_cat1[0] == 0x1234u && u32_cat1[1] == 0
        && u32_cat2[0] == 0x1234u && u32_cat2[1] == 0);
    struct SmallAlR5 __attribute__((aligned(32))) aligned_obj;
    aligned_obj.c = 7;
    int nbf_ok = ((int)g_nbf_r4.s.x == 1 && (int)g_nbf_r4.s.y == 1
        && (int)g_nbf_flt_r5.s.x == 1 && (int)g_nbf_flt_r5.s.y == 0
        && g_u64bf_r6.v == 9223372036854779904ULL
        && _Alignof(aligned_obj) == 32 && aligned_obj.c == 7);
    return (int)g_bbf_r2.x * 100000 + (n == -3 ? 10000 : 0) + ((int)neg128 == -2 ? 1000 : 0)
        + (prod_fp == -0.5 && fp_cmp && exact_ok ? 100 : 0)
        + (idx_ok && nbf_ok ? 10 : 0) + hi_ok;
}

int main(void) {
    struct S3 s3 = mk3((struct S3){1, 2, 3});
    struct S5 s5 = mk5((struct S5){{1, 2, 3, 4, 5}});
    struct S7 s7 = mk7((struct S7){{1, 2, 3, 4, 5, 6, 7}});
    struct S12 (*fn12)(struct S12) = mk12;
    struct S12 s12 = fn12((struct S12){1, 2, 3});
    struct S24 s24 = mk24((struct S24){10, 20, 30});
    struct HfaArr h = mkhfa((struct HfaArr){{1.0f, 2.0f, 3.0f}});
    struct BfPromo bp; bp.b = 5;
    big_bss[0] = 1; big_bss[16777215] = 2;
    printf("P001=%d ABI=%d,%d,%d,%d,%lld,%.0f P008=%zu,%zu,%zu,%zu P009=%.2f,%.2f,%d,%d,%d P010=%d P101=%d P102=%d,%d,%d,%d,%d P103=%d P104=%d P105=%d P112=%d P116=%d P206=%d,%d,%d,%d R2=%d\n",
           test_p001(),
           s3.a + s3.b + s3.c, s5.b[0] + s5.b[4], s7.b[0] + s7.b[6],
           s12.a + s12.b + s12.c, s24.a + s24.b + s24.c,
           (double)(h.v[0] + h.v[1] + h.v[2]),
           sizeof(struct BfLayout1), offsetof(struct BfLayout1, c),
           sizeof(struct BfLayout2), offsetof(struct BfLayout2, c),
           g_d, (double)g_f, g_i, (int)g_b2, (int)g_b256,
           test_p010(), test_p101(), E_P102_A, E_P102_B, E_P102_HEX, E_P102_COND, E_P102_F32,
           test_p103(bp), test_p104(), test_p105(3), test_p112(),
           (int)big_bss[0] + (int)big_bss[16777215],
           g_gen_d, g_gen_i, g_gen_not, g_gen_cond,
           test_r2_c_soundness(1.5));
    return 0;
}
