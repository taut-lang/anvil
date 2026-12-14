// carve-dg: exec std=c++17 diff=1 expect=dg154:0,3,5
#include <stdio.h>
template <typename... Ts> constexpr int count_t() { return (int)sizeof...(Ts); }
int main() {
    printf("dg154:%d,%d,%d\n",
           count_t<>(), count_t<int, double, char>(),
           count_t<int, int, int, int, int>());
    return 0;
}
