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

/* P2-01: physical line splicing BEFORE comment stripping */
static int test_p201(void) {
    // skipped \
    return 1;
    return 2;
}

/* P2-02: __VA_OPT__ tests expanded variadic args */
#define EMPTY
#define FOPT(...) 0 __VA_OPT__(+1)
static int k_p202_empty = FOPT(EMPTY);
static int k_p202_one   = FOPT(1);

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
    printf("P201=%d P202=%d,%d P203=[%s] P204=%d P207=%d,%d\n",
           test_p201(), k_p202_empty, k_p202_one, p_p203, n_p204, test_p207_off(), test_p207_on());
    return 0;
}
