#include <stdio.h>
typedef int (*op_t)(int, int);
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static int xorf(int a, int b) { return a ^ b; }
static op_t ops[4] = { add, sub, mul, xorf };
int main(void) {
    int acc = 10;
    for (int i = 0; i < 4; ++i) acc = ops[i](acc, i + 3);
    printf("t145:%d\n", acc);
    return 0;
}
