#include <stdio.h>
#include <stddef.h>
int main(void) {
    int a[10];
    for (int i = 0; i < 10; i++) a[i] = i * i;
    int* mid = &a[5];
    ptrdiff_t d = &a[9] - &a[2];
    printf("t84:%d,%d,%lld\n", mid[-3], mid[3], (long long)d);
    return 0;
}
