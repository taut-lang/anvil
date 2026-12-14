#include <stdio.h>
#include <stddef.h>
struct Big { long long a[3]; int b; };
int main(void) {
    struct Big arr[8];
    ptrdiff_t d1 = &arr[7] - &arr[2];
    ptrdiff_t d2 = &arr[1] - &arr[6];
    printf("t137:%ld,%ld,%zu\n", (long)d1, (long)d2, sizeof(struct Big));
    return 0;
}
