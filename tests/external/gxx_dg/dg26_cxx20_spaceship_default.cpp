// carve-dg: exec std=c++20 diff=1 expect=dg26:1,0,1,1
#include <stdio.h>
#include <compare>
struct Ver {
    int maj;
    int min;
    auto operator<=>(const Ver&) const = default;
};
int main(void) {
    Ver a{1, 2}, b{1, 5}, c{1, 2};
    printf("dg26:%d,%d,%d,%d\n", (int)(a < b), (int)(a > b), (int)(a == c), (int)(b >= a));
    return 0;
}
