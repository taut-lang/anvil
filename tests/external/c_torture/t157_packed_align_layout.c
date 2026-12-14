#include <stdio.h>
#include <stddef.h>
struct __attribute__((packed)) Pk { char a; int b; short c; };
struct __attribute__((aligned(16))) Al16 { int x; };
int main(void) {
    struct Pk p = { 7, 100000, -5 };
    printf("t157:%zu,%zu,%zu,%zu|%d,%d,%d\n",
           sizeof(struct Pk), offsetof(struct Pk, b), offsetof(struct Pk, c),
           _Alignof(struct Al16), (int)p.a, p.b, (int)p.c);
    return 0;
}
