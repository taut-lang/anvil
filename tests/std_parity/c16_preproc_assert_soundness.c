/* std-parity: std=c23 */
/* Regression suite covering P1-11, P2-01, P2-02, P2-03, P2-04, P2-07 */
#include <stdio.h>

/* P1-11: hex digits (0xB) & unsigned #if (0x8000000000000000) */
#if 0xB != 11
#error hex parsing failed
#endif
#if 0x8000000000000000 < 0
#error unsigned comparison failed
#endif
#if 0xB + 0b101 != 16
#error hex+bin failed
#endif

/* P2-01 / F6: physical line splicing BEFORE comment stripping + physical __LINE__ */
static int test_p201(void) {
    // skipped \
    return 1;
#line 100
    int ln_spliced = \
__LINE__;
    int ln_next = __LINE__;
    return 2 + (ln_spliced == 101 ? 10 : 0) + (ln_next == 102 ? 100 : 0);
}

/* F2: macro-immune wide/UTF string prefixes */
#define L
#define u
static int test_f2_prefix(void) {
    return (int)sizeof(L"A") * 10 + (int)sizeof(u"A");
}
#undef L
#undef u

/* P2-02: __VA_OPT__ tests expanded variadic args + empty placemarker paste */
#define EMPTY
#define FOPT(...) 0 __VA_OPT__(+1)
static int k_p202_empty = FOPT(EMPTY);
static int k_p202_one   = FOPT(1);
#define DECL_OPT(...) int ## __VA_OPT__(32) va_opt_var = 77;
static int test_p202_paste(void) {
    DECL_OPT()
    return va_opt_var;
}

/* P2-03: token pasting ignores ## coming from macro arguments */
#define S(x) #x
#define W(x) S(x)
static const char *p_p203 = W(a ## b);

/* P2-04: 4096+ expansion steps succeed via O(N) stack + iterative expr checking */
#define X +1
#define A X X X X X X X X
#define B A A A A A A A A
#define C B B B B B B B B
static int n_p204 = 0 C C C C C C C C;

/* P2-07: reconfigurable <assert.h> across NDEBUG toggles */
#define NDEBUG
#include <assert.h>
static int test_p207_off(void) {
    int n = 0;
    assert(++n);
    return n;
}
#undef NDEBUG
#include <assert.h>
static int test_p207_on(void) {
    int n = 0;
    assert(++n);
    return n;
}

int main(void) {
    printf("P201=%d F2=%d P202=%d,%d,%d P203=[%s] P204=%d P207=%d,%d\n",
           test_p201(), test_f2_prefix(), k_p202_empty, k_p202_one, test_p202_paste(),
           p_p203, n_p204, test_p207_off(), test_p207_on());
    return 0;
}
