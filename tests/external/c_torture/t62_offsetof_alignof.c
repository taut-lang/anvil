#include <stdio.h>
#include <stddef.h>
#include <stdalign.h>
struct Sub { char a; int b; };
struct Top { char tag; struct Sub sub[2]; _Alignas(16) long long tail; };
int main(void) {
    printf("t62:%zu,%zu,%zu,%zu\n",
           offsetof(struct Top, sub[1].b),
           alignof(struct Top),
           offsetof(struct Top, tail),
           sizeof(struct Top));
    return (offsetof(struct Top, sub[1].b) == 16 && alignof(struct Top) == 16 && offsetof(struct Top, tail) == 32 && sizeof(struct Top) == 48) ? 0 : 1;
}
