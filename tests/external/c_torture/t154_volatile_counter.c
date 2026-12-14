#include <stdio.h>
int main(void) {
    volatile int v = 0;
    for (int i = 1; i <= 10; ++i) v = v + i;
    printf("t154:%d\n", (int)v);
    return 0;
}
