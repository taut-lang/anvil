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

/* P0-09: static float/int initializers */
static double g_d = -1.5;
static float  g_f = -1.75f;
static int    g_i = 1.5;

/* P0-10: C11 _Atomic implicit RMW */
static _Atomic int g_atom = 10;
static int test_p010(void) {
    int old1 = g_atom++;
    g_atom += 5;
    int cur = ++g_atom;
    g_atom -= 2;
    return old1 * 10000 + cur * 100 + g_atom;
}

/* P1-01: compound arithmetic usual conversions */
static int test_p101(void) {
    int x = -3;
    x /= 2u;
    int y = 3;
    y *= 0.5;
    return (x == 2147483646 ? 10 : 0) + y;
}

/* P1-02: constant evaluation width & signedness */
enum {
    E_P102_A = (-1 < 1u),
    E_P102_B = ((~0u >> 31) == 1)
};

/* P1-03: narrow unsigned bitfield integer promotion */
struct BfPromo { unsigned b : 3; };
static int test_p103(struct BfPromo s) { return s.b < -1; }

/* P1-04: long double layout parity */
static int test_p104(void) { return sizeof(long double) == __SIZEOF_LONG_DOUBLE__; }

/* P1-05: fixed outer dim wrapping inner VLA + single dim eval */
static int vla_evals = 0;
static int vla_bump(int n) { vla_evals += 1; return n; }
static int test_p105(int n) {
    int a[2][vla_bump(n)];
    int s1 = (int)sizeof a;
    int s2 = (int)sizeof a;
    a[1][n - 1] = 42;
    return vla_evals * 100000 + s1 * 1000 + s2 * 10 + (a[1][n - 1] == 42);
}

/* P1-12: wide & UTF string prefixes */
static int test_p112(void) {
    const wchar_t *wp = L"AB";
    return (int)sizeof(L"A") * 10000 + (int)sizeof(u"AB") * 100 + (int)sizeof(U"ABC")
         + (wp[0] == 65 && wp[1] == 66 && wp[2] == 0);
}

/* P1-16: large zero-initialized BSS */
static char big_bss[16777216];

/* P2-06: global _Generic selection */
static int g_gen_d = _Generic(1.0, int: 1, double: 2);
static int g_gen_i = _Generic(1, int: 10, double: 20);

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
    printf("P001=%d ABI=%d,%d,%d,%d,%lld,%.0f P008=%zu,%zu,%zu,%zu P009=%.2f,%.2f,%d P010=%d P101=%d P102=%d,%d P103=%d P104=%d P105=%d P112=%d P116=%d P206=%d,%d\n",
           test_p001(),
           s3.a + s3.b + s3.c, s5.b[0] + s5.b[4], s7.b[0] + s7.b[6],
           s12.a + s12.b + s12.c, s24.a + s24.b + s24.c,
           (double)(h.v[0] + h.v[1] + h.v[2]),
           sizeof(struct BfLayout1), offsetof(struct BfLayout1, c),
           sizeof(struct BfLayout2), offsetof(struct BfLayout2, c),
           g_d, (double)g_f, g_i,
           test_p010(), test_p101(), E_P102_A, E_P102_B,
           test_p103(bp), test_p104(), test_p105(3), test_p112(),
           (int)big_bss[0] + (int)big_bss[16777215],
           g_gen_d, g_gen_i);
    return 0;
}
