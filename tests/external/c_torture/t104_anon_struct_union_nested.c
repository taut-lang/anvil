#include <stdio.h>
struct Val {
    int kind;
    union {
        struct { int lo, hi; };
        long long full;
    };
};
int main(void) {
    struct Val v;
    v.kind = 1; v.lo = 11; v.hi = 22;
    printf("t104:%d,%d,%d\n", v.kind, v.lo, v.hi);
    return 0;
}
