// carve-dg: exec std=c++20 diff=0 expect=dg107:60
#include <ranges>
#include <stdio.h>
#include <vector>
int main() {
    std::vector<int> v;
    for (int i = 1; i <= 6; ++i) v.push_back(i);
    auto evens = std::views::filter(v, [](int x) { return x % 2 == 0; });
    auto scaled = std::views::transform(evens, [](int x) { return x * 5; });
    int s = 0;
    for (size_t i = 0; i < scaled.size(); ++i) s += scaled[i];
    printf("dg107:%d\n", s);
    return 0;
}
