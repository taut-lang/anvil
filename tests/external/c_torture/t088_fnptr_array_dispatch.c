#include <stdio.h>
typedef int (*op_fn)(int, int);
static int f_add(int a, int b) { return a + b; }
static int f_sub(int a, int b) { return a - b; }
static int f_mul(int a, int b) { return a * b; }
static int f_xor(int a, int b) { return a ^ b; }
static op_fn ops[4] = { f_add, f_sub, f_mul, f_xor };
int main(void) {
    int acc = 7;
    for (int i = 0; i < 4; i++) acc = ops[i](acc, i + 3);
    printf("t88:%d\n", acc);
    return 0;
}
