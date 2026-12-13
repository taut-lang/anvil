#include <stdio.h>
#include <stdalign.h>
#include <stdint.h>
struct CacheLine { alignas(32) int v; };
static struct CacheLine gc[2];
int main(void) {
    alignas(16) int stk = 42;
    gc[0].v = 7; gc[1].v = 9;
    uintptr_t p0 = (uintptr_t)&gc[0];
    uintptr_t p1 = (uintptr_t)&gc[1];
    uintptr_t ps = (uintptr_t)&stk;
    printf("t105:%d,%d,%d,%d,%d\n", (int)alignof(struct CacheLine), (int)sizeof(struct CacheLine),
           (int)(p0 % 16 == 0), (int)(p1 - p0), (int)(ps % 16 == 0));
    return 0;
}
