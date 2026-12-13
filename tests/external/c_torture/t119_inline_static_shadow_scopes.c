#include <stdio.h>
static int x = 100;
static inline int add_inner(int x) {
    int s = x;
    {
        int x = 7;
        s += x;
    }
    return s + x;
}
int main(void) {
    printf("t119:%d,%d\n", add_inner(5), x);
    return 0;
}
