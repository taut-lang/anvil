// carve-dg: exec std=c++20 diff=1 expect=dg168:1,1,1,0
#include <stdio.h>
#include <compare>
struct Ver {
    int maj, min, pat;
    auto operator<=>(const Ver&) const = default;
};
int main() {
    Ver a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3};
    printf("dg168:%d,%d,%d,%d\n", a < b ? 1 : 0, a == c ? 1 : 0, b >= a ? 1 : 0, a > b ? 1 : 0);
    return 0;
}
