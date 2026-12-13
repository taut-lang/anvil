// anvil-dg: exec std=c++23 diff=1 expect=dg110:24,111,23
#include <mdspan>
#include <stdio.h>
int main() {
    int data[24];
    for (int i = 0; i < 24; ++i) data[i] = i;
    std::mdspan<int, std::dextents<size_t, 3>> m(data, 2, 3, 4);
    m[1, 2, 1] = 111;
    printf("dg110:%d,%d,%d\n", (int)m.size(), m[1, 2, 1], m[1, 2, 3]);
    return 0;
}
