// anvil-dg: exec std=c++20 diff=1 expect=dg105:1,1,0,1
#include <compare>
#include <stdio.h>
struct Ver {
    int major; int minor;
    auto operator<=>(const Ver&) const = default;
};
int main() {
    Ver a{1, 2}, b{1, 5}, c{2, 0};
    printf("dg105:%d,%d,%d,%d\n", (int)(a < b), (int)(b < c), (int)(c < a), (int)(a == Ver{1, 2}));
    return 0;
}
