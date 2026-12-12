#include <stdio.h>
#include <stddef.h>

_Static_assert(sizeof(int) == 4, "int must be 4 bytes");

static inline int sq(int x) { return x * x; }
inline int add_one(int x) { return x + 1; }

_Noreturn static void never_called(void) {
    for (;;) {}
}

_Thread_local int tls_acc = 100;

static void copy_restrict(int *restrict dst, const int *restrict src, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i] + 1;
}

struct Rec {
    char c;
    int x;
    long long y;
};

int main(void) {
    int src[3] = { 2, 4, 6 };
    int dst[3] = { 0 };
    copy_restrict(dst, src, 3);
    tls_acc += sq(5) + add_one(9);
    if (tls_acc < 0) never_called();
    printf("c11kw:%d,%d,%d,%d\n",
           tls_acc, dst[0] + dst[1] + dst[2],
           (int)offsetof(struct Rec, x), (int)offsetof(struct Rec, y));
    return 0;
}
