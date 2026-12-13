#include <stdio.h>
#include <stdint.h>
struct CW { uint32_t a : 20; uint32_t b : 20; uint32_t c : 20; };
int main(void) {
    struct CW x = { 0xABCDEu, 0x54321u, 0xFFFFFu };
    printf("t66:%x,%x,%x,%d\n", x.a, x.b, x.c, (int)sizeof(struct CW));
    return 0;
}
