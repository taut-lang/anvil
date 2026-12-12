// 15_gnu_stmt_expr.c — GNU C (-std=gnu17): ({ ... }) statement expressions & , ##__VA_ARGS__
#include <stdio.h>

#ifndef __GNUC__
#error "expected __GNUC__ in gnu17 mode"
#endif

#define MAX_GNU(a, b) ({ \
    __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a > _b ? _a : _b; \
})

#define CALL_ADD(x, ...) add_pair(x, ##__VA_ARGS__)

static int add_pair(int a, int b) { return a + b; }
static int ret_self(int a) { return a; }

#define CALL_ONE(x, ...) ret_self(x, ##__VA_ARGS__)

int main(void) {
    int m = MAX_GNU(10 + 5, 22);
    int s = CALL_ADD(12, 30);
    int o = CALL_ONE(99);
    printf("gnu:%d,%d,%d\n", m, s, o);
    return (m == 22 && s == 42 && o == 99) ? 0 : 1;
}
