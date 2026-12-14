// carve-dg: exec std=c++23 diff=0 expect=dg192:150
#include <stdio.h>
#include <mdspan>
int main() {
    int buf[6] = {10, 20, 30, 40, 50, 0};
    std::mdspan<int, std::extents<size_t, 2, 3>> m(buf);
    int s = 0;
    for (size_t i = 0; i < m.extent(0); ++i)
        for (size_t j = 0; j < m.extent(1); ++j) s += m[i, j];
    printf("dg192:%d\n", s);
    return 0;
}
