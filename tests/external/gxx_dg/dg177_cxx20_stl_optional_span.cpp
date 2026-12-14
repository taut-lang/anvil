// carve-dg: exec std=c++20 diff=1 expect=dg177:0,42|15
#include <stdio.h>
#include <optional>
#include <span>
static int sum_span(std::span<const int> sp) {
    int s = 0;
    for (size_t i = 0; i < sp.size(); ++i) s += sp[i];
    return s;
}
int main() {
    std::optional<int> a;
    std::optional<int> b(42);
    int arr[5] = {1, 2, 3, 4, 5};
    printf("dg177:%d,%d|%d\n", a.has_value() ? 1 : 0, b.value_or(0), sum_span(std::span<const int>(arr, 5)));
    return 0;
}
