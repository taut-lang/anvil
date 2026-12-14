#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint32_t a = 5u, b = 10u;
    uint32_t diff = a - b;
    printf("t223:%u,%d,%d\n", diff, diff > 1000000u, (int32_t)diff);
    return 0;
}
