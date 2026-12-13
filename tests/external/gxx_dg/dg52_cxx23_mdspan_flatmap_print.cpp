// anvil-dg: exec std=c++23 diff=0 expect=dg52:14,3,200
#include <mdspan>
#include <flat_map>
#include <print>
int main(void) {
    int buf[6] = {1, 2, 3, 4, 5, 6};
    std::mdspan<int, std::dextents<size_t, 2>> m(buf, 2, 3);
    int s = m[0, 1] + m[1, 0] + m[1, 2];
    std::flat_map<int, int> fm;
    fm[2] = 200; fm[1] = 100; fm[3] = 300;
    std::println("dg52:{},{},{}", s + 2, (int)fm.size(), fm[2]);
    return 0;
}
