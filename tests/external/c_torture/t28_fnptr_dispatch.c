#include <stdio.h>
typedef int (*op_t)(int, int);
static int f_add(int a, int b) { return a + b; }
static int f_sub(int a, int b) { return a - b; }
static int f_mul(int a, int b) { return a * b; }
static int f_xor(int a, int b) { return a ^ b; }
int main(void) {
    op_t ops[4] = { f_add, f_sub, f_mul, f_xor };
    int v = 10;
    for (int i = 0; i < 4; ++i) v = ops[i](v, i + 3);
    printf("t28:%d\n", v);
    return (v == 43) ? 0 : 1;
}
