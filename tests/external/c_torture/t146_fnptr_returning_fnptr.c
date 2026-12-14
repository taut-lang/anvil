#include <stdio.h>
static int f1(int x) { return x * 3 + 1; }
static int f2(int x) { return x * 5 - 2; }
static int (*pick(int k))(int) { return (k & 1) ? f1 : f2; }
int main(void) {
    printf("t146:%d,%d\n", pick(1)(7), pick(2)(7));
    return 0;
}
