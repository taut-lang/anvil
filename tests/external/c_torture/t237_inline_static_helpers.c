#include <stdio.h>
static inline int clamp(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
int main(void) {
    printf("t237:%d,%d,%d\n", clamp(-5, 0, 10), clamp(6, 0, 10), clamp(42, 0, 10));
    return 0;
}
