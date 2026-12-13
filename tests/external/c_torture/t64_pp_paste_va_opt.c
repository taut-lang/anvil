#include <stdio.h>
#define CAT2(a, b) a ## b
#define CAT(a, b) CAT2(a, b)
#define SUM_CALL(base, ...) sum_n(base __VA_OPT__(,) __VA_ARGS__)
static int REC_val = 40;
#define REC_val (1 + REC_val)
static int sum_n(int a, int b) { return a + b; }
static int sum_n1(int a) { return a; }
int main(void) {
    int v1 = REC_val;
    int v2 = SUM_CALL(10, 32);
    int v3 = CAT(sum_, n1)(7);
    printf("t64:%d,%d,%d\n", v1, v2, v3);
    return (v1 == 41 && v2 == 42 && v3 == 7) ? 0 : 1;
}
