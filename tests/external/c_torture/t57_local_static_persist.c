#include <stdio.h>
static int next_fib(void) {
    static int a = 0, b = 1;
    int r = a;
    int c = a + b;
    a = b; b = c;
    return r;
}
int main(void) {
    int last = 0;
    for (int i = 0; i < 10; ++i) last = next_fib();
    printf("t57:%d\n", last);
    return (last == 34) ? 0 : 1;
}
