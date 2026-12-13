// carve-dg: exec std=c++20 diff=1 expect=dg28:55
#include <stdio.h>
constexpr int sum_dyn(int n) {
    int* p = new int[n];
    for (int i = 0; i < n; ++i) p[i] = i + 1;
    int s = 0;
    for (int i = 0; i < n; ++i) s += p[i];
    delete[] p;
    return s;
}
static_assert(sum_dyn(10) == 55);
int main(void) {
    constexpr int s = sum_dyn(10);
    printf("dg28:%d\n", s);
    return 0;
}
